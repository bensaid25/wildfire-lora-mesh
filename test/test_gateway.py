"""Unit tests for the gateway logic. No hardware or g++ needed."""
import hashlib
import hmac
import pathlib
import struct
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / "gateway"))
import gateway as gw

KEY = bytes(range(16))


def packet(src=1, seq=1, temp=2500, hum=5000, smoke=100, flame=0, key=KEY):
    raw = struct.pack(gw.FORMAT, 1, 1, src, seq, 5, temp, hum, smoke, flame, 255, bytes(8))
    tag = hmac.new(key, raw[:8] + raw[9:17], hashlib.sha256).digest()[:8]
    return raw[:17] + tag


def reading(**values):
    return gw.decode(packet(**values), {1: KEY})


class DecodeTests(unittest.TestCase):
    def test_valid_packet(self):
        self.assertEqual(reading(seq=7)["sequence"], 7)

    def test_wrong_key_rejected(self):
        self.assertIsNone(reading(key=bytes(16)))

    def test_unknown_node_rejected(self):
        self.assertIsNone(reading(src=9))

    def test_wrong_length_rejected(self):
        self.assertIsNone(gw.decode(packet()[:-1], {1: KEY}))

    def test_missing_sensor_values(self):
        r = reading(temp=-32768, hum=65535)
        self.assertIsNone(r["temperature"])
        self.assertIsNone(r["humidity"])


class DetectionTests(unittest.TestCase):
    def level(self, **values):
        return gw.node_level(gw.indicators(reading(**values)))

    def test_levels(self):
        self.assertEqual(self.level(), 0)
        self.assertEqual(self.level(smoke=2500), 1)
        self.assertEqual(self.level(temp=6000, smoke=2500), 2)
        self.assertEqual(self.level(flame=1, smoke=2500), 3)

    def test_neighbor_confirms_fire(self):
        recent = {1: (2, 1000), 2: (2, 990)}
        self.assertEqual(gw.alert_level(1, recent, {1: [2]}, 1000), 3)

    def test_old_neighbor_warning_ignored(self):
        recent = {1: (2, 1000), 2: (2, 1000 - gw.WINDOW_S - 1)}
        self.assertEqual(gw.alert_level(1, recent, {1: [2]}, 1000), 2)


if __name__ == "__main__":
    unittest.main()
