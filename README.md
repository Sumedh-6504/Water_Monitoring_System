<div align="center">

# 💧 IoT Water Quality Monitoring System

### Real-time TDS & Turbidity Monitoring with Cloud Analytics and SMS Alerting

[![ESP32](https://img.shields.io/badge/ESP32-Microcontroller-blue?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![ThingSpeak](https://img.shields.io/badge/ThingSpeak-Cloud_IoT-green?style=for-the-badge&logo=mathworks&logoColor=white)](https://thingspeak.com/)
[![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Twilio](https://img.shields.io/badge/Twilio-SMS_Alerts-F22F46?style=for-the-badge&logo=twilio&logoColor=white)](https://www.twilio.com/)
[![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)](LICENSE)
[![Live Demo](https://img.shields.io/badge/🔴_Live_Demo-ThingSpeak_Dashboard-ff6b35?style=for-the-badge)](https://thingspeak.mathworks.com/channels/2948757)

<br/>

An **ESP32-based IoT system** that continuously monitors water quality parameters — **Total Dissolved Solids (TDS)** and **Turbidity** — streams real-time data to a **ThingSpeak cloud dashboard**, and triggers **SMS alerts via Twilio** when contamination thresholds are breached.

<br/>

<img src="system-architecture.png" alt="System Architecture Flow Chart" width="500"/>

*System architecture flow chart*

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Live Deployment](#-live-deployment)
- [Key Features](#-key-features)
- [System Architecture](#-system-architecture)
- [Hardware Components](#-hardware-components)
- [Pin Configuration](#-pin-configuration)
- [Software & Services](#-software--services)
- [Setup & Installation](#-setup--installation)
- [Threshold Configuration](#-threshold-configuration)
- [Results & Visualization](#-results--visualization)
- [Experiment Setup](#-experiment-setup)
- [Project Structure](#-project-structure)
- [Future Enhancements](#-future-enhancements)
- [Contributing](#-contributing)
- [License](#-license)

---

## 🔍 Overview

Access to **clean drinking water** remains a critical challenge globally. Traditional water testing methods are manual, slow, and expensive — making it difficult to detect contamination events in real-time.

This project addresses that gap by building a **low-cost, IoT-enabled water quality monitoring system** that:

- Reads water quality parameters every **16 seconds**
- Publishes data to a **cloud dashboard** for remote visualization
- Sends **instant SMS notifications** when unsafe levels are detected
- Costs under **₹2,000 (~$25)** in total hardware

> **SDG Alignment**: This project directly supports **UN Sustainable Development Goal 6 — Clean Water and Sanitation**.

---

## 🌐 Live Deployment

<div align="center">

### 👉 [**View the Live ThingSpeak Dashboard →**](https://thingspeak.mathworks.com/channels/2948757)

</div>

The system is deployed and publicly accessible on **ThingSpeak** (Channel ID: `2948757`). You can explore:

| Resource | Link |
|----------|------|
| 📊 **Live Dashboard** | [thingspeak.mathworks.com/channels/2948757](https://thingspeak.mathworks.com/channels/2948757) |
| 📈 **TDS Chart (Field 1)** | [Live TDS Graph](https://thingspeak.com/channels/2948757/charts/1?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15) |
| 📉 **Turbidity Chart (Field 2)** | [Live Turbidity Graph](https://thingspeak.com/channels/2948757/charts/2?bgcolor=%23ffffff&color=%23d62020&dynamic=true&results=60&type=line&update=15) |
| 🔄 **Raw Data (JSON)** | [Feed JSON](https://thingspeak.mathworks.com/channels/2948757/feed.json) |
| 📁 **Raw Data (CSV)** | [Feed CSV](https://thingspeak.mathworks.com/channels/2948757/feed.csv) |

> **Note**: The dashboard updates in real-time when the ESP32 hardware is powered on and connected to Wi-Fi.

---

## ✨ Key Features

| Feature | Description |
|---------|-------------|
| 🔬 **Dual-Sensor Monitoring** | Measures both TDS (ppm) and Turbidity (NTU) simultaneously |
| 📡 **Wi-Fi Cloud Streaming** | Real-time data pushed to ThingSpeak every 16 seconds |
| 📊 **Live Dashboard** | Interactive graphs and gauges on ThingSpeak for remote monitoring |
| 📲 **SMS Alerting** | Automated SMS via ThingHTTP + Twilio when thresholds are exceeded |
| 🌡️ **Temperature Compensation** | TDS readings are compensated for ambient temperature drift |
| 🔐 **Environment Variables** | Sensitive credentials stored securely via `.env` configuration |
| ⚡ **Low Power** | Efficient ESP32-based design suitable for continuous field deployment |

---

## 🏗 System Architecture

```
┌─────────────────┐     ┌─────────────────┐
│   TDS Sensor    │     │ Turbidity Sensor │
│ (Analog Signal) │     │ (Analog Signal)  │
└────────┬────────┘     └────────┬─────────┘
         │ GPIO34                │ GPIO35
         ▼                      ▼
┌─────────────────────────────────────────┐
│            ESP32 Microcontroller        │
│                                         │
│  • ADC Conversion (12-bit, 3.3V ref)   │
│  • TDS Calculation (polynomial model)  │
│  • Temperature Compensation            │
│  • Threshold Evaluation                │
└────────────────┬────────────────────────┘
                 │ Wi-Fi (HTTP GET)
                 ▼
┌─────────────────────────────────────────┐
│          ThingSpeak Cloud Platform      │
│                                         │
│  • Field 1: TDS (ppm)                  │
│  • Field 2: Turbidity (NTU)            │
│  • Live Graphs & Gauge Widgets         │
└────────────────┬────────────────────────┘
                 │ ThingHTTP Trigger
                 ▼
┌─────────────────────────────────────────┐
│          Twilio SMS Gateway             │
│                                         │
│  • Alert: "Water quality unsafe!"      │
│  • Triggered when TDS > 100 ppm       │
│    or Turbidity > 400 NTU             │
└─────────────────────────────────────────┘
```

---

## 🔧 Hardware Components

| Component | Specification | Purpose |
|-----------|--------------|---------|
| **ESP32 DevKit V1** | Dual-core 240 MHz, Wi-Fi + BLE | Main microcontroller & connectivity |
| **TDS Sensor Module** | Analog output, 0–1000 ppm | Measures Total Dissolved Solids |
| **Turbidity Sensor** | Analog output, 0–3000 NTU | Measures water clarity / suspended particles |
| **Breadboard** | 830-point | Prototyping connections |
| **Jumper Wires** | Male-to-Male, Male-to-Female | Sensor-to-ESP32 wiring |
| **USB Cable** | Micro-USB | Power supply & serial programming |

---

## 📌 Pin Configuration

```
ESP32 GPIO34 (ADC1_CH6) ◄──── TDS Sensor Signal
ESP32 GPIO35 (ADC1_CH7) ◄──── Turbidity Sensor Signal
ESP32 3V3              ──────► Sensor VCC (both)
ESP32 GND              ──────► Sensor GND (both)
```

---

## 💻 Software & Services

| Tool / Service | Role |
|---------------|------|
| **Arduino IDE** | Firmware development & flashing |
| **ESP32 Board Package** | Arduino core for ESP32 targets |
| **ThingSpeak** | IoT cloud platform for data logging & visualization |
| **ThingHTTP** | ThingSpeak app for triggering external HTTP requests |
| **Twilio** | Programmable SMS API for alert delivery |

---

## 🚀 Setup & Installation

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (v2.0+)
- ESP32 Board Manager installed ([guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html))
- A [ThingSpeak](https://thingspeak.com/) account with a channel configured (2 fields)
- A [Twilio](https://www.twilio.com/) account with a verified phone number
- ThingHTTP app configured on ThingSpeak (linked to Twilio)

### Steps

1. **Clone the repository**
   ```bash
   git clone https://github.com/Sumedh-6504/Water_Monitoring_System.git
   cd Water_Monitoring_System
   ```

2. **Configure environment variables**
   
   Create a `.env` file in the project root:
   ```env
   WIFI_SSID="your_wifi_ssid"
   WIFI_PASSWORD="your_wifi_password"
   API_KEY="your_thingspeak_write_api_key"
   ThingHTTP_API_KEY="your_thinghttp_api_key"
   ```

3. **Open in Arduino IDE**
   
   Open `water_monitor.ino` in the Arduino IDE.

4. **Select Board & Port**
   - Board: `ESP32 Dev Module`
   - Upload Speed: `921600`
   - Port: Select the COM port for your ESP32

5. **Upload & Monitor**
   ```
   Upload the sketch → Open Serial Monitor (921600 baud) → Observe live readings
   ```

---

## ⚙️ Threshold Configuration

The system triggers an **SMS alert** when either parameter exceeds safe limits:

| Parameter | Safe Range | Alert Threshold | Unit |
|-----------|-----------|----------------|------|
| **TDS** | 0 – 100 | > 100 | ppm (parts per million) |
| **Turbidity** | 0 – 400 | > 400 | NTU (Nephelometric Turbidity Units) |

> **Note**: According to WHO guidelines, TDS below 300 ppm is considered *excellent* for drinking water. The 100 ppm threshold used here is intentionally conservative for demonstration purposes.

To customize thresholds, modify line **61** in `water_monitor.ino`:

```cpp
if (tds_value > 100.0 || turb_value > 400) {
```

---

## 📊 Results & Visualization

### ThingSpeak Dashboard

Real-time data is visualized on the ThingSpeak cloud dashboard with interactive charts:

<div align="center">

| TDS Readings Over Time | Turbidity Readings Over Time |
|:---:|:---:|
| ![TDS Graph](result_images/tds-graph.png) | ![Turbidity Graph](result_images/turbidity-grpah.png) |

</div>

### Live PPM Gauge Widget

<div align="center">

<img src="result_images/ppm-meter.png" alt="PPM Gauge showing 172.68 ppm" width="280"/>

*ThingSpeak gauge widget displaying real-time TDS reading (172.68 ppm)*

</div>

---

## 🧪 Experiment Setup

The system was tested with **multiple water samples** of varying quality to validate sensor accuracy and alert triggering:

<div align="center">

| Full Experiment Setup | Water Samples Under Test |
|:---:|:---:|
| ![Experiment Setup](experiments/experiment-02.jpeg) | ![Water Samples](experiments/water.png) |

</div>

**Test samples included:**
- 🥛 **Clean filtered water** — baseline reading (low TDS, low turbidity)
- 🟠 **Turbid / muddy water** — high suspended particles (triggered turbidity alert)
- 🧪 **Dissolved solids sample** — elevated mineral content (triggered TDS alert)

---

## 📁 Project Structure

```
Water_Monitoring_System/
├── water_monitor.ino        # Main ESP32 firmware (Arduino sketch)
├── .env                     # Environment variables (Wi-Fi, API keys)
├── system-architecture.png  # System flow chart diagram
├── experiments/             # Lab experiment photos
│   ├── experiment-02.jpeg
│   ├── led-blink.png
│   ├── water.png
│   └── image copy.png
├── result_images/           # ThingSpeak dashboard screenshots
│   ├── tds-graph.png
│   ├── turbidity-grpah.png
│   └── ppm-meter.png
└── README.md                # Project documentation (this file)
```

---

## 🔮 Future Enhancements

- [ ] **pH Sensor Integration** — Add a pH probe for comprehensive water quality profiling
- [ ] **ML-Based Anomaly Detection** — Train a lightweight model on historical data to predict contamination events
- [ ] **Solar-Powered Deployment** — Add a solar panel + battery for remote/off-grid installations
- [ ] **MQTT Protocol** — Migrate from HTTP to MQTT for lower latency and bidirectional communication
- [ ] **Mobile App Dashboard** — Build a companion Flutter/React Native app for on-the-go monitoring
- [ ] **Multi-Node Network** — Deploy multiple sensor nodes across a water distribution network
- [ ] **OTA Firmware Updates** — Enable over-the-air updates for deployed units

---

## 🤝 Contributing

Contributions are welcome! If you'd like to improve this project:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/ph-sensor`)
3. Commit your changes (`git commit -m 'Add pH sensor support'`)
4. Push to the branch (`git push origin feature/ph-sensor`)
5. Open a Pull Request

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">

**Built with ❤️ using ESP32, ThingSpeak, and Twilio**

*If this project helped you, consider giving it a ⭐!*

</div>
