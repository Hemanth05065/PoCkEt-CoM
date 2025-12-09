/*
  Filename: Receiver.ino
  Role: Gateway Node (Receives LoRa -> Sends to Firebase)
  Hardware: ESP32 + LoRa SX1278 + LEDs + OLED
*/

#include <SPI.h>
#include <LoRa.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <Wire.h>

// --- USER CONFIGURATION ---
#define WIFI_SSID "Hemanth"         
#define WIFI_PASSWORD "qwertyuiopasd" 

// Your Firebase Config
#define API_KEY "AIzaSyBvdX4yJnZ5DpR_7VxbRDy39waVpkMtqcY"
#define DATABASE_URL "pocketcomm-f2b40-default-rtdb.asia-southeast1.firebasedatabase.app" 

// --- PIN DEFINITIONS ---

// LoRa Pins
#define SCK_PIN    18
#define MISO_PIN   19
#define MOSI_PIN   23
#define SS_PIN     5
#define RST_PIN    14
#define DIO0_PIN   26
#define BAND       433E6

// Status LEDs
#define LED_RX_IND 2   // GPIO 2: Blinks on LoRa Receive
#define LED_WIFI   4   // GPIO 4: Solid ON when Wi-Fi Connected

// OLED Pins (If attached)
#define OLED_SDA   21
#define OLED_SCL   22

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  
  // 1. Setup LEDs
  pinMode(LED_RX_IND, OUTPUT);
  pinMode(LED_WIFI, OUTPUT);
  digitalWrite(LED_RX_IND, LOW);
  digitalWrite(LED_WIFI, LOW);

  // 2. Connect to Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    // Blink Wi-Fi LED while trying to connect
    digitalWrite(LED_WIFI, !digitalRead(LED_WIFI)); 
    delay(300);
  }
  // Wi-Fi Connected: Set LED 4 Solid ON
  digitalWrite(LED_WIFI, HIGH); 
  Serial.println("\nWi-Fi Connected!");

  // 3. Connect to Firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("Firebase Auth Success");
  } else {
    Serial.printf("Auth Failed: %s\n", config.signer.signupError.message.c_str());
  }
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // 4. Start LoRa
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  
  if (!LoRa.begin(BAND)) {
    Serial.println("LoRa Error: Check wiring.");
    while (1) {
       // Blink RX LED fast to show error
       digitalWrite(LED_RX_IND, HIGH); delay(100); digitalWrite(LED_RX_IND, LOW); delay(100);
    }
  }
  Serial.println("LoRa Receiver Listening...");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    // Message Received!
    digitalWrite(LED_RX_IND, HIGH); // Turn ON RX LED
    
    String incomingMsg = "";
    while (LoRa.available()) {
      incomingMsg += (char)LoRa.read();
    }
    
    Serial.print("Received: ");
    Serial.println(incomingMsg);

    // Upload to Firebase
    String path = "/messages/" + String(millis()); 
    
    if (Firebase.ready()) {
      Firebase.RTDB.setString(&fbdo, path + "/text", incomingMsg);
      Firebase.RTDB.setString(&fbdo, path + "/status", "New");
      Serial.println("Uploaded to Cloud!");
    } else {
      Serial.println("Firebase Error: " + fbdo.errorReason());
    }
    
    delay(200); 
    digitalWrite(LED_RX_IND, LOW); // Turn OFF RX LED
  }
}