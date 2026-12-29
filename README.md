# 🔥 Secure Wildfire Detection Network

**A fault-tolerant, multi-hop LoRa sensor mesh for early wildfire detection.**

![ESP32](https://img.shields.io/badge/ESP32-node-red) ![LoRa](https://img.shields.io/badge/LoRa-mesh-blue) ![Raspberry Pi](https://img.shields.io/badge/Raspberry%20Pi-gateway-c51a4a) ![Python](https://img.shields.io/badge/Python-3776AB) ![C/C++](https://img.shields.io/badge/Embedded-C%2FC%2B%2B-00599C)

## 📑 Contents

[Overview](#-overview) · [Architecture](#️-architecture) · [How It Works](#️-how-it-works) · [Features](#-key-features) · [Structure](#-project-structure) · [Getting Started](#-getting-started) · [Tests](#-tests) · [Roadmap](#️-roadmap)

> **Status:** firmware and gateway code are written, but not yet validated on hardware.

## 📖 Overview

Forest fires often start in areas where mobile coverage is limited or nonexistent. This personal project is an IoT network that monitors different forest zones without relying on cellular infrastructure. ESP32 sensor nodes communicate over LoRa and relay data hop by hop until it reaches a gateway connected to a Raspberry Pi.

## 🎯 Objectives

- Detect wildfires early in areas without cellular coverage
- Extend range through multi-hop relaying
- Tolerate node failures
- Accept data only from authenticated nodes
- Reduce false alarms by correlating data from multiple sensors

## 🏗️ Architecture

![Wildfire LoRa mesh architecture](docs/architecture.png)

*Conceptual view. In this implementation, a single Raspberry Pi gateway handles storage and analysis.*

| Component | Code | Role |
|---|---|---|
| Sensor node (ESP32) | `src/node` | Reads sensors, signs and sends data, then deep sleeps |
| Relay node (ESP32) | `src/relay` | Forwards packets and drops duplicates |
| Bridge (ESP32) | `src/bridge` | Receives LoRa packets and sends them to the Pi over USB |
| Gateway (Raspberry Pi) | `gateway` | Verifies, stores, correlates and raises alerts |

Full details: [ARCHITECTURE.md](ARCHITECTURE.md)

## ⚙️ How It Works

```mermaid
flowchart LR
    A[Sense] --> B[Send over LoRa] --> C[Relay hop by hop] --> D[Collect at gateway] --> E[Correlate] --> F[Alert]
```

1. **Sense:** each ESP32 node reads its sensors in its zone.
2. **Send:** the node transmits its data over LoRa.
3. **Relay:** neighboring nodes forward the message toward the gateway.
4. **Collect:** the Raspberry Pi gateway receives data from across the mesh.
5. **Correlate:** readings from several sensors are compared before a fire is suspected.
6. **Alert:** a confirmed anomaly is reported.

## ✨ Key Features

- **Multi-hop flooding:** relays forward packets with a hop limit (TTL) and a random delay to reduce collisions.
- **Node authentication:** each packet carries a truncated HMAC-SHA256 tag made with the node's key.
- **Replay protection:** the gateway rejects sequence numbers it has already accepted.
- **Multi-sensor correlation:** alert levels combine temperature, humidity, smoke, flame and neighboring nodes.
- **Low power:** sensor nodes sleep between readings and wake more often during a warning.
- **Silent node detection:** the gateway reports a node that stops sending.

## 🛠️ Tech Stack

| Area | Technology |
|---|---|
| Microcontroller | ESP32 |
| Communication | LoRa |
| Gateway | Raspberry Pi |
| Languages | Embedded C/C++, Python |

## 📂 Project Structure

```
├── include/    # pins, radio settings, key template
├── lib/        # packet format and HMAC-SHA256
├── src/        # node, relay and bridge firmware
├── gateway/    # Python gateway
├── test/       # protocol test
├── docs/       # architecture diagram
└── platformio.ini
```

## 🚀 Getting Started

**Requirements:** PlatformIO, Python 3, ESP32 boards with LoRa modules, and a Raspberry Pi. Sensor nodes use an SHT31, an MQ-2 and an IR flame sensor. Check pins and radio frequency in `include/config.h`.

```bash
git clone https://github.com/bensaid25/wildfire-lora-mesh.git
cd wildfire-lora-mesh
cp include/secrets.example.h include/secrets.h   # set a unique ID and random key
pio run -e node -t upload
pio run -e relay -t upload
pio run -e bridge -t upload

cd gateway
cp keys.example.json keys.json                   # same IDs and keys as the nodes
pip install -r requirements.txt
python gateway.py /dev/ttyUSB0
```

## 🧪 Tests

No hardware is needed.

```bash
python test/test_gateway.py    # gateway: packet checks and alert levels
python test/test_protocol.py   # C++ encoder and Python decoder agree (needs g++)
```

These tests do not cover the radio, sensors, relay or replay rejection.

## 🗺️ Roadmap

- [x] Packet authentication
- [x] Multi-sensor correlation logic
- [ ] Test on hardware
- [ ] Measure range, delivery rate and power consumption
- [ ] Calibrate alert thresholds
- [ ] Add a monitoring dashboard

## 👩‍💻 Author

**Chadha Ben Said**, computer engineering student at ENSI
[GitHub](https://github.com/bensaid25) · [LinkedIn](https://www.linkedin.com/in/chadha-ben-said-bb884531a/)
