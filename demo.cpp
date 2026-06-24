/*
 * Simple WiFi/BT Scanner with OLED Display
 * Hardware: ESP32 + SSD1306 OLED (I2C)
 */

#include <WiFi.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Scan results
int wifiCount = 0;
int btCount = 0;
String topSSID = "";
int topRSSI = -100;
String topBT = "";
int btRSSI = -100;

class MyBLECallback : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice device) {
    if (device.getRSSI() > btRSSI) {
      btRSSI = device.getRSSI();
      topBT = device.getName().c_str();
      if (topBT.length() == 0) topBT = "Unknown";
    }
    btCount++;
  }
};

void setup() {
  Serial.begin(115200);
  
  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed!");
    while(1);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Initializing...");
  display.display();
  
  // Initialize WiFi
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  
  // Initialize BLE
  BLEDevice::init("");
  
  delay(1000);
}

void loop() {
  // Reset counters
  wifiCount = 0;
  btCount = 0;
  topRSSI = -100;
  btRSSI = -100;
  topSSID = "";
  topBT = "";
  
  // Scan WiFi
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Scanning WiFi...");
  display.display();
  
  int found = WiFi.scanNetworks();
  wifiCount = found;
  
  for(int i = 0; i < found; i++) {
    if(WiFi.RSSI(i) > topRSSI) {
      topRSSI = WiFi.RSSI(i);
      topSSID = WiFi.SSID(i);
    }
  }
  WiFi.scanDelete();
  
  // Scan Bluetooth
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Scanning BT...");
  display.display();
  
  BLEScan* pScan = BLEDevice::getScan();
  pScan->setAdvertisedDeviceCallbacks(new MyBLECallback());
  pScan->setActiveScan(true);
  pScan->start(5);
  
  // Display Results
  display.clearDisplay();
  display.setCursor(0, 0);
  
  // WiFi Info
  display.print("WiFi: ");
  display.print(wifiCount);
  display.println(" nets");
  
  if(topSSID.length() > 0) {
    display.print("Top: ");
    display.println(topSSID.substring(0, 15));
    display.print("Sig: ");
    display.print(topRSSI);
    display.println(" dBm");
  }
  
  display.println("---");
  
  // BT Info
  display.print("BT: ");
  display.print(btCount);
  display.println(" devs");
  
  if(topBT.length() > 0) {
    display.print("Top: ");
    display.println(topBT.substring(0, 15));
    display.print("Sig: ");
    display.print(btRSSI);
    display.println(" dBm");
  }
  
  display.display();
  
  // Also print to serial
  Serial.println("\n=== Scan Results ===");
  Serial.printf("WiFi Networks: %d\n", wifiCount);
  Serial.printf("Strongest: %s (%d dBm)\n", topSSID.c_str(), topRSSI);
  Serial.printf("BT Devices: %d\n", btCount);
  Serial.printf("Strongest: %s (%d dBm)\n", topBT.c_str(), btRSSI);
  
  delay(3000);
}
