/*
  Filename: Transmitter.ino
  Role: Sender Node
  Hardware: ESP32 + LoRa SX1278 + LEDs + GPS + OLED
*/

#include <SPI.h>
#include <LoRa.h>
#include "BluetoothSerial.h"
#include <Wire.h>

// --- 1. PIN DEFINITIONS ---

// LoRa SX1278
#define SCK_PIN    18
#define MISO_PIN   19
#define MOSI_PIN   23
#define SS_PIN     5
#define RST_PIN    14
#define DIO0_PIN   26
#define BAND       433E6 

// Status LEDs
#define LED_POWER  2   // Always ON
#define LED_BT     4   // ON when Phone Connected
#define LED_TX     15  // Blink on Transmit

// GPS Pins
#define GPS_RX     16  // Connects to GPS TX
#define GPS_TX     17  // Connects to GPS RX

// OLED Pins
#define OLED_SDA   21
#define OLED_SCL   22

BluetoothSerial SerialBT;

// Bluetooth Event Callback
void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param) {
  if (event == ESP_SPP_SRV_OPEN_EVT) {
    Serial.println("Bluetooth Connected");
    digitalWrite(LED_BT, HIGH); // LED 4 ON
  } else if (event == ESP_SPP_CLOSE_EVT) {
    Serial.println("Bluetooth Disconnected");
    digitalWrite(LED_BT, LOW);  // LED 4 OFF
  }
}

void setup() {
  Serial.begin(115200);
  
  // 1. Setup LEDs
  pinMode(LED_POWER, OUTPUT);
  pinMode(LED_BT, OUTPUT);
  pinMode(LED_TX, OUTPUT);
  
  digitalWrite(LED_POWER, HIGH); // Power LED ON
  digitalWrite(LED_BT, LOW);
  digitalWrite(LED_TX, LOW);

  // 2. Start Bluetooth
  SerialBT.register_callback(btCallback);
  SerialBT.begin("PocketComm_Transmitter"); 
  Serial.println("Bluetooth Started! Ready to pair.");

  // 3. Start LoRa
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  
  if (!LoRa.begin(BAND)) {
    Serial.println("LoRa Error: Failed to start.");
    while (1) {
      // Fast blink TX LED to indicate Hardware Error
      digitalWrite(LED_TX, HIGH); delay(100); digitalWrite(LED_TX, LOW); delay(100);
    }
  }
  Serial.println("LoRa Transmitter Ready.");
}

void loop() {
  // Check if phone sent a message via Bluetooth
  if (SerialBT.available()) {
    String message = SerialBT.readString();
    message.trim(); 
    
    if (message.length() > 0) {
      Serial.print("Sending Packet: ");
      Serial.println(message);
      
      // Visual feedback: Turn on TX LED
      digitalWrite(LED_TX, HIGH); 

      // Send via LoRa
      LoRa.beginPacket();
      LoRa.print(message);
      LoRa.endPacket();
      
      // Visual feedback: Turn off TX LED
      delay(200); 
      digitalWrite(LED_TX, LOW);
      
      SerialBT.println("Message Sent via LoRa!"); 
    }
  }
  delay(20);
}