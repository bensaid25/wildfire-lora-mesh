# System Architecture

## 1. Overview

```mermaid
flowchart LR
    subgraph Forest
        S1[Sensor node 1] -. LoRa .-> R1[Relay A]
        S2[Sensor node 2] -. LoRa .-> R1
        S3[Sensor node 3] -. LoRa .-> R2[Relay B]
        R1 <-. LoRa .-> R2
    end
    R1 -. LoRa .-> G
    R2 -. LoRa .-> G
    subgraph Gateway [Raspberry Pi gateway]
        G[LoRa receiver] --> V[Verify] --> C[Correlate] --> A[Alerts]
        V --> D[(SQLite)]
    end
```

## 2. Components

| Component | Hardware | Software | Role |
|---|---|---|---|
| Sensor node | ESP32, LoRa module, sensors, battery | C/C++ | Measures, signs and sends; sleeps between readings |
| Relay node | ESP32, LoRa module, solar-charged battery | C/C++ | Listens continuously and forwards |
| Gateway | Raspberry Pi, LoRa module (SPI) | Python | Verifies, stores, correlates and alerts |

Suggested sensors: temperature and humidity (SHT31 or BME280), smoke or gas (MQ-2) and an IR flame detector. The MQ-2 has a heater that draws significant power, which matters on battery.

## 3. Node Firmware

```mermaid
flowchart LR
    W[Wake] --> R[Read sensors] --> B[Build packet] --> S[Sign] --> T[Transmit] --> Z[Deep sleep]
```

A node shortens its sleep interval when readings cross a warning threshold.

## 4. Packet Format (25 bytes)

| Field | Bytes | Purpose |
|---|---|---|
| Version | 1 | Protocol version |
| Type | 1 | Data, alert or heartbeat |
| Source ID | 2 | Sending node |
| Sequence | 4 | Duplicate and replay detection |
| TTL | 1 | Remaining hops |
| Temperature | 2 | Reading |
| Humidity | 2 | Reading |
| Smoke | 2 | Reading |
| Flame | 1 | Detected or not |
| Battery | 1 | Charge level |
| MAC | 8 | Authentication tag |

## 5. Routing: Managed Flooding

1. A relay receives a packet.
2. It drops it if the pair (source, sequence) was already seen.
3. It drops it if TTL is 0; otherwise it lowers TTL by 1.
4. It waits a short random delay to limit collisions, then retransmits.

No routing table is needed, and a failed relay is bypassed when another one is in range.

## 6. Security

- Each node has its own secret key, also known by the gateway.
- The MAC is HMAC-SHA256 truncated to 8 bytes, over every field except TTL and the MAC itself.
- The gateway rejects unknown IDs, bad tags and sequence numbers already used.
- Nodes save their sequence counter in flash so it survives reboots.
- Keys are never committed to the repository.

Data is authenticated but not encrypted.

## 7. Fire Detection Logic

| Condition | Level |
|---|---|
| One indicator above threshold | Watch |
| Two different indicators on one node | Warning |
| Warnings from two neighboring nodes, or flame plus smoke | Fire alert |

Indicators are high or fast-rising temperature, low humidity, smoke and flame. Thresholds must be calibrated in the field.

## 8. Failure Handling

| Failure | Response |
|---|---|
| Relay down | Other relays in range carry the traffic |
| Node silent | Gateway flags it after 3 missed heartbeats |
| Low battery | Reported in each packet |
| Gateway restart | Last sequence numbers are reloaded from SQLite |

## 9. Deployment Constraints

Choose the LoRa frequency band and duty cycle according to local radio regulations. Range depends on vegetation and terrain, so measure it on site before placing nodes.
