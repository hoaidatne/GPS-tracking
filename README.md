Real-time GPS Tracking System

Introduction
The **Real-time GPS Tracking System** is designed to monitor and track device locations in real time using **ESP32, GPS NEO-6M, MQTT (HiveMQ Cloud), Firebase Realtime Database, and Node-RED**.  
This project enables remote tracking through a **web or mobile GUI**.

Features
- Collects GPS coordinates from **NEO-6M GPS module via UART**.  
- Supports **dynamic Wi-Fi configuration** using WiFiManager.  
- Publishes GPS data securely to **HiveMQ Cloud MQTT Broker** over TLS.  
- Stores data in **Firebase Realtime Database**.  
- Real-time location displayed on a **custom GUI**.

Hardware Connection
- VCC (GPS) → 3V3 (ESP32)  
- GND (GPS) → GND (ESP32)  
- TX (GPS) → RX2 (GPIO16, ESP32)  
- RX (GPS) → TX2 (GPIO17, ESP32)

Project Structure
-Broker_MQTT/ → HiveMQ setup & configs
-GUI/ → Custom interface files
-Node-red/ → Node-RED flows (MQTT → Firebase)
-fire_base/ → Firebase setup files
-real_time_GPS_tracking_system.ino → ESP32 Arduino code
-connection.png → Hardware wiring diagram
-Real_time_GPS_tracking_system_EN.pdf → Documentation (English)
-Real_time_GPS_tracking_system_VN.pdf → Documentation (Vietnamese)

Installation & Usage
1.Configure HiveMQ Cloud Broker.
2.Setup Firebase Realtime Database.
3.Upload real_time_GPS_tracking_system.ino to ESP32.
4.Run Node-RED and import the provided flow.
5.Open the GUI to view device locations in real time.

Contact
Author: Hoai Dat
Email: lehoaidat1603@gmail.com
GitHub: hoaidatne
