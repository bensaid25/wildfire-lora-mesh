#include <Adafruit_SHT31.h>
#include <Preferences.h>
#include <Wire.h>
#include "packet.h"
#include "radio.h"
#include "secrets.h"

// The node does all its work in setup(), then deep sleeps.
void setup() {
    Serial.begin(115200);
    pinMode(PIN_FLAME, INPUT_PULLUP);

    Adafruit_SHT31 sht;
    bool shtOk = sht.begin(0x44);
    float t = shtOk ? sht.readTemperature() : NAN;
    float h = shtOk ? sht.readHumidity() : NAN;
    int smoke = analogRead(PIN_SMOKE);
    bool flame = digitalRead(PIN_FLAME) == LOW;
    bool warning = flame || smoke > SMOKE_WARNING || t > TEMP_WARNING_C;

    // Persist the sequence number so it never repeats after a reboot.
    Preferences prefs;
    prefs.begin("mesh", false);
    uint32_t sequence = prefs.getUInt("seq", 0) + 1;
    prefs.putUInt("seq", sequence);
    prefs.end();

    Reading r{};
    r.type = warning ? PACKET_ALERT : PACKET_DATA;
    r.source = NODE_ID;
    r.sequence = sequence;
    r.ttl = INITIAL_TTL;
    r.temperature = isnan(t) ? INT16_MIN : static_cast<int16_t>(t * 100);
    r.humidity = isnan(h) ? UINT16_MAX : static_cast<uint16_t>(h * 100);
    r.smoke = smoke;
    r.flame = flame;
    r.battery = 255;  // add a voltage divider to measure it

    uint8_t packet[PACKET_SIZE];
    encodePacket(r, NODE_KEY, sizeof(NODE_KEY), packet);
    radioBegin();
    radioSend(packet, PACKET_SIZE);
    LoRa.sleep();

    Serial.printf("sent seq=%u temp=%.1f smoke=%d flame=%d\n", sequence, t, smoke, flame);
    esp_sleep_enable_timer_wakeup((warning ? SLEEP_WARNING_S : SLEEP_NORMAL_S) * 1000000ULL);
    esp_deep_sleep_start();
}

void loop() {}
