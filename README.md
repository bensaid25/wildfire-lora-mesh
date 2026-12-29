# 🔥 Secure Wildfire Detection Network

**A fault-tolerant, multi-hop LoRa sensor mesh for early wildfire detection.**

![ESP32](https://img.shields.io/badge/ESP32-node-red) ![LoRa](https://img.shields.io/badge/LoRa-mesh-blue) ![Raspberry Pi](https://img.shields.io/badge/Raspberry%20Pi-gateway-c51a4a) ![Python](https://img.shields.io/badge/Python-3776AB) ![C/C++](https://img.shields.io/badge/Embedded-C%2FC%2B%2B-00599C)

## 📑 Contents

[Overview](#-overview) · [Architecture](#️-architecture) · [How It Works](#️-how-it-works) · [Features](#-key-features) · [Challenges](#-design-challenges) · [Roadmap](#️-roadmap)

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

| Layer | Role |
|---|---|
| Sensor nodes (ESP32) | Monitor forest zones and send readings over LoRa |
| LoRa mesh | Relays data from node to node toward the gateway |
| Gateway (Raspberry Pi) | Collects the data coming from the mesh |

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

- **Multi-hop communication:** data travels through intermediate nodes, reaching beyond a single radio link.
- **Fault tolerance:** the mesh is designed to keep working when a node fails.
- **Node authentication** *(in progress)*: verifies the identity of each node.
- **Multi-sensor correlation** *(in progress)*: cross-checks several sensors to limit false alarms.

## 🛠️ Tech Stack

| Area | Technology |
|---|---|
| Microcontroller | ESP32 |
| Communication | LoRa |
| Gateway | Raspberry Pi |
| Languages | Embedded C/C++, Python |

## 🧩 Design Challenges

| Challenge | Why it matters | Approach |
|---|---|---|
| No mobile coverage | Nodes cannot reach the internet directly | Long-range LoRa links |
| Distance and vegetation | A single radio link may not reach the gateway | Multi-hop relaying |
| Node failure | A damaged node must not isolate a zone | Alternative paths through the mesh |
| Fake or unknown nodes | False data could trigger or hide alerts | Node authentication |
| False alarms | One noisy sensor should not raise an alert | Multi-sensor correlation |

## 🗺️ Roadmap

- [ ] Complete node authentication
- [ ] Complete multi-sensor correlation
- [ ] Measure range and packet delivery rate in wooded areas
- [ ] Measure and optimize node power consumption
- [ ] Add a monitoring dashboard

## 🧠 Skills Developed

Embedded systems, wireless communication, C/C++ programming, and the design of distributed, fault-tolerant systems.

## 👩‍💻 Author

**Chadha Ben Said**, computer engineering student at ENSI
[GitHub](https://github.com/bensaid25) · [LinkedIn](https://www.linkedin.com/in/chadha-ben-said-bb884531a/)
