#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
// =================== Network credentials ===================
const char* ssid = "DBPRO R&D";
const char* password = "dbpro@2025";
// =================== UDP settings ===================
WiFiUDP Udp;
const char* remoteIP = "184.168.21.164";  // IP of the device you are sending data to
const int remotePort = 12345;            // Port on the remote device
// const char* remoteIP = "139.59.60.64";  // IP of the device you are sending data to
// const int remotePort = 12345;            // Port on the remote device

//  const char* remoteIP = "192.168.230.101";  // IP of the device you are sending data to3
//  const int remotePort = 12345;            // Port on the remote device
int scanTime = 2; // in seconds
BLEScan* pBLEScan;
// =================== JSON output ===================
String jsonOutput;
// =================== JSON data example ===================                                                                          
struct Board {
    int id;
    String macAddress;
    int liquidDetected;       // 0, 1, or -1
    unsigned long lastDetected; // Timestamp of last detection
    String power;               // "on" or "off"
};
// / ======== Add 10 devices here ========
Board boards[] = {
    {1,  "01:05:04:03:02:01", -1, 0, "off"},
    {2,  "02:05:04:03:02:01", -1, 0, "off"},
    {3,  "04:05:04:03:02:01", -1, 0, "off"},
    {4,  "05:05:04:03:02:01", -1, 0, "off"},
    {5,  "06:05:04:03:02:01", -1, 0, "off"},
    {6,  "07:05:04:03:02:01", -1, 0, "off"},
    {7,  "08:05:04:03:02:01", -1, 0, "off"},
    {8,  "09:05:04:03:02:01", -1, 0, "off"},
    {9,  "10:05:04:03:02:01", -1, 0, "off"},
    {10, "11:05:04:03:02:01", -1, 0, "off"},
    {11, "12:05:04:03:02:01", -1, 0, "off"},
    // {12, "19:05:04:03:02:01", -1, 0, "off"},
    // {13, "20:05:04:03:02:01", -1, 0, "off"},
    // {14, "15:05:04:03:02:01", -1, 0, "off"},

};
// =================== BLE Scan Callback ===================
class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) override {
        String deviceMAC = advertisedDevice.getAddress().toString().c_str();
        bool deviceFound = false;

        for (int i = 0; i < sizeof(boards) / sizeof(boards[0]); i++) {
            if (deviceMAC == boards[i].macAddress) {
                Serial.printf("Device with MAC %s found (Board %d)\n", deviceMAC.c_str(), boards[i].id);

                // Update last detected time and power status
                boards[i].lastDetected = millis();
                boards[i].power = "on"; // Device found, set power to "on"
                boards[i].liquidDetected = 0; // Default to 0 when found
                deviceFound = true;

                // Check if manufacturer data exists
                if (advertisedDevice.haveManufacturerData()) {
                    String manufacturerData = advertisedDevice.getManufacturerData();
                    Serial.print("Manufacturer Data: ");
                    for (int j = 0; j < manufacturerData.length(); j++) {
                        Serial.print((uint8_t)manufacturerData[j], HEX);
                        Serial.print(" ");
                    }
                    Serial.println();

                    // Ensure at least 3 bytes of manufacturer data
                    if (manufacturerData.length() >= 3) {
                        uint8_t data[3];
                        manufacturerData.toCharArray((char*)data, manufacturerData.length() + 1);

                        // Get the last byte
                        uint8_t lastByte = data[2];

                        // Interpret last byte for liquid detection
                        if (lastByte > 0) {
                            boards[i].liquidDetected = 1;  // Liquid detected
                        } else {
                            boards[i].liquidDetected = 0;  // No liquid detected
                        }
                    }
                }
            }
        }

        // If not found, mark as off and undetected
        if (!deviceFound) {
            for (int i = 0; i < sizeof(boards) / sizeof(boards[0]); i++) {
                if (boards[i].macAddress == deviceMAC) {
                    boards[i].liquidDetected = -1;
                    boards[i].power = "off";
                }
            }
        }
    }
};

// =================== Helper Function ===================
String padNumber(int number, int width) {
    String result = String(number);
    while (result.length() < width) {
        result = "0" + result;
    }
    return result;
}
// =================== Setup Function ===================
void setup() {
    Serial.begin(115200);

    // Connect to Wi-Fi
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");

    // Begin UDP communication
    Udp.begin(12345); // Local UDP port

    // Initialize BLE
    BLEDevice::init("");
    pBLEScan = BLEDevice::getScan();
    pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);
}
// =================== Loop Function ===================
void loop() {
    // Perform BLE scan
    pBLEScan->start(scanTime, false);

    // Update undetected boards based on last detection time
    unsigned long currentTime = millis();
    for (int i = 0; i < sizeof(boards) / sizeof(boards[0]); i++) {
        if (currentTime - boards[i].lastDetected > (scanTime * 1000)) {
            boards[i].liquidDetected = -1;
            boards[i].power = "off";
        }
    }

    // Generate JSON output
    jsonOutput = "[";
    for (int i = 0; i < sizeof(boards) / sizeof(boards[0]); i++) {
        jsonOutput += "{";
        jsonOutput += "\"Board\": \"ID" + padNumber(boards[i].id, 3) + "\", ";
        jsonOutput += "\"liquid_detected\": " + String(boards[i].liquidDetected) + ", ";
        jsonOutput += "\"Batterystatus\": \"" + boards[i].power + "\"";
        jsonOutput += "}";

        if (i < sizeof(boards) / sizeof(boards[0]) - 1) {
            jsonOutput += ", ";
        }
    }
    jsonOutput += "]";

    // Print JSON output
    Serial.println(jsonOutput);

    // Clear BLE results to free memory
    pBLEScan->clearResults();

    // Send JSON data via UDP
    sendJsonData(jsonOutput);
}
// =================== UDP Sending Function ===================
void sendJsonData(String json) {
    // Start a UDP packet
    Udp.beginPacket(remoteIP, remotePort);

    // Send JSON string as bytes
    for (int i = 0; i < json.length(); i++) {
        Udp.write(json[i]);
    }
// End packet and send
    Udp.endPacket();
// Debug output
    Serial.println("Sent JSON data: " + json);
}
