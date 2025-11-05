"# Drip" 
# 💧 ESP32 BLE Liquid Detection Monitor (UDP + Wi-Fi)

## 📘 Overview
This project uses an **ESP32** to scan nearby **BLE (Bluetooth Low Energy)** devices — each representing a **sensor board**.  
The ESP32 reads the **MAC address** and **Manufacturer Data** from each BLE device, interprets the sensor status (e.g., **liquid detected** or **not detected**), and sends all sensor information as a **JSON packet** over **UDP** to a remote server.

---

## ⚙️ Features
✅ Scans up to **11 BLE sensor boards**  
✅ Detects **liquid presence** from Manufacturer Data  
✅ Sends all board statuses in one **JSON array** via UDP  
✅ Wi-Fi reconnection handling  
✅ Tracks **battery power status** (“on” or “off”)  
✅ Auto marks inactive boards as **offline** if not detected  
✅ JSON output for easy integration with backend or dashboard  

---

## 🧩 Hardware Requirements
| Component | Description |
|------------|-------------|
| **ESP32 Board** | Acts as BLE scanner + Wi-Fi UDP sender |
| **BLE Beacon Boards** | BLE devices broadcasting manufacturer data (liquid sensors) |
| **Wi-Fi Network** | Used for UDP data transfer |
| **PC/Server** | Receives JSON data via UDP port |






