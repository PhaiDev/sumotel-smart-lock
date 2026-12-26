# SUMOTEL Room Lock (ESP32)

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?logo=espressif)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D?logo=arduino)
![Build](https://img.shields.io/badge/Build-PlatformIO-FF7F00?logo=platformio)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus)
![Display](https://img.shields.io/badge/Display-LCD%2016x2%20I2C-4CAF50)
![JSON](https://img.shields.io/badge/Parser-ArduinoJson%20v7-orange)

ระบบล็อกประตูอัจฉริยะสำหรับห้องพัก (SUMOTEL) บนบอร์ด **ESP32** ที่ดึงรหัส PIN จาก REST API ผ่าน Wi-Fi แสดงผลบนจอ **LCD 16x2 (I2C)** รับรหัสจาก **4x4 Matrix Keypad** และสั่งปลดล็อกผ่าน **Relay**

---

## Tech Stack

- **Microcontroller:** ESP32 (`esp32dev`)
- **Framework & Build System:** Arduino Framework on Espressif 32 (`PlatformIO`)
- **Networking & API:**
  - `WiFi` (ESP32 built-in) — เชื่อมต่อเครือข่ายไร้สาย
  - `HTTPClient` & `ArduinoHttpClient` (`^0.5.0`) — ดึงข้อมูล PIN จาก Backend API (`GET /api/book`)
  - `ArduinoJson` (`^7.0.0`) — แปลง JSON response (`doc[0]["pinCode"]`)
- **Hardware Libraries:**
  - `LiquidCrystal_I2C` (`^1.1.4`) — ควบคุมจอ LCD 16x2 ผ่าน I2C (`0x27`)
  - `Keypad` (`^3.1.1`) — อ่านค่าจากปุ่มกด 4x4 Matrix Keypad
  - `ESP32Servo` (`^0.13.0`) — ไลบรารีเสริมในโปรเจค

---

## Features

- เชื่อมต่อ Wi-Fi และดึง PIN ล่าสุดจาก API อัตโนมัติเมื่อเปิดเครื่อง
- แสดงสถานะการเชื่อมต่อ, IP Address, การกรอกรหัสแบบซ่อนตัวเลข (`*`), และสถานะปลดล็อกบนจอ LCD 16x2
- กด `#` เพื่อยืนยันรหัส PIN และ `*` เพื่อล้างรหัสที่กรอก
- สั่งเปิด Relay นาน 3 วินาทีเมื่อรหัสถูกต้อง
- ระบบป้องกันการเดารหัส: ผิดครบ 3 ครั้ง ล็อกการกรอกชั่วคราว 30 วินาทีพร้อมนับถอยหลัง

---

## Hardware Pinout (ESP32)

| Component | Pin / Signal | ESP32 GPIO |
| :--- | :--- | :--- |
| **LCD 16x2 (I2C)** | SDA | `GPIO 25` |
| **LCD 16x2 (I2C)** | SCL | `GPIO 16` |
| **Relay Module** | IN | `GPIO 27` |
| **Keypad 4x4 (Rows)** | R1, R2, R3, R4 | `19, 21, 22, 23` |
| **Keypad 4x4 (Cols)** | C1, C2, C3, C4 | `18, 5, 17, 13` |

> **หมายเหตุ:** ค่าเริ่มต้น I2C Address ของจอ LCD คือ `0x27` (สามารถปรับได้ที่ `#define LCD_ADDR` ใน `src/main.cpp` หากจอของคุณใช้ `0x3F`)

---

## Configuration & Setup

1. เปิดไฟล์ `src/main.cpp` และแก้ไขค่าการเชื่อมต่อก่อนอัปโหลดลงบอร์ด:
   ```cpp
   const char* WIFI_SSID = "YOUR_SSID";
   const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
   const char* API_URL = "http://YOUR_SERVER_IP:3000/api/book";
   ```
2. Build และ Upload ด้วย PlatformIO:
   ```bash
   pio run
   pio run --target upload
   pio device monitor -b 115200
   ```
