"""Checks that the C++ encoder and the Python gateway agree. Needs g++."""
import pathlib
import subprocess
import sys
import tempfile

root = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(root / "gateway"))
from gateway import alert_level, decode, indicators, node_level

lib = root / "lib" / "protocol"
with tempfile.TemporaryDirectory() as tmp:
    exe = str(pathlib.Path(tmp) / "encode")
    subprocess.run(["g++", "-std=c++11", "-Wall", "-I", str(lib), str(root / "test" / "encode.cpp"),
                    str(lib / "packet.cpp"), str(lib / "sha256.cpp"), "-o", exe], check=True)
    raw = bytes.fromhex(subprocess.check_output([exe], text=True).strip())

keys = {1: bytes(range(16))}
r = decode(raw, keys)
assert r and r["sequence"] == 42 and r["temperature"] == 61.5 and r["flame"]
assert decode(raw[:8] + b"\x00" + raw[9:], keys), "TTL change must stay valid"
assert decode(raw[:10] + bytes([raw[10] ^ 1]) + raw[11:], keys) is None, "tampering accepted"
assert node_level(indicators(r)) == 3
assert alert_level(1, {1: (2, 100), 2: (2, 90)}, {1: [2]}, 100) == 3
print("All tests passed")
