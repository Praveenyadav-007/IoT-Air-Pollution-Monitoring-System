# 🌍 IoT Air Pollution Monitoring System

An **IoT-based environmental monitoring project** using **ESP8266**, **DHT11**, **MQ gas sensor**, **LCD display**, and **Blynk IoT Cloud**.

---

## 🧠 Features
- Real-time **Temperature**, **Humidity**, and **Gas Level** monitoring
- Data sent to **Blynk mobile dashboard**
- LCD display for live readings
- **Relay** control (fan/alarm) for high temperature or gas leak
- Non-blocking code using **BlynkTimer**

---

## ⚙️ Components
| Component | Description |
|------------|-------------|
| ESP8266 (NodeMCU) | Main controller |
| DHT11 | Temperature & Humidity sensor |
| MQ-135 / MQ-2 | Air quality sensor |
| 16x2 I2C LCD | Display readings |
| Relay module | Controls external devices |
| Blynk IoT App | Cloud visualization |

---

## 🔌 Pin Connections
| ESP8266 Pin | Component | Description |
|--------------|------------|-------------|
| D4 | DHT11 | Temp & Humidity |
| D5 | MQ135 / MQ2 | Gas sensor |
| D7 | Relay | Fan / Alarm |
| SDA, SCL | LCD | I2C Display |

---

## 📱 Blynk Setup
1. Create a new template on [Blynk Cloud](https://blynk.cloud).
2. Select **ESP8266** as the device.
3. Add widgets:
   - **V0** → Temperature
   - **V1** → Gas Sensor (LED or Value Display)
   - **V2** → Humidity
4. Copy the **Auth Token** into the code.

---

## 🚀 Upload Instructions
1. Install Arduino IDE.
2. Add **ESP8266 board** via Boards Manager.
3. Install libraries:
   - `Blynk`
   - `DHT sensor library`
   - `LiquidCrystal_I2C`
4. Update WiFi credentials & Auth Token in code.
5. Upload to NodeMCU.

---

## 📊 Output
- LCD displays temperature, humidity, and alerts.
- Blynk dashboard shows live sensor data.
- Relay triggers when:
  - Temperature > 34°C
  - Gas detected.

---

## 🧩 Future Improvements
- Add Air Quality Index (AQI) calculation.
- Integrate with Google Sheets or ThingSpeak.
- Add automatic fan/ventilation system.

---


IoT | Embedded Systems | Data Science  
🌐 GitHub: [your-github-username](https://github.com/your-github-username)
