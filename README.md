# PoCkEt-CoM 📡

**An off-grid SOS messenger for when the mobile network is down.**

Type a message on your phone, and it travels over Bluetooth to a pocket ESP32, then over long-range **LoRa radio** to a gateway node, which pushes it to a live web "command center". No cell tower needed between the person and the gateway.

```text
 Phone ──Bluetooth──▶ Sender node ──LoRa 433 MHz──▶ Gateway node ──Wi-Fi──▶ Firebase RTDB ──▶ Dashboard
         (Serial BT)   ESP32 + SX1278                ESP32 + SX1278                         dashboard.html
```

## Hardware

| Node | Parts | Role |
|---|---|---|
| **Sender** (`PocketCommSender/Transmitter`) | ESP32, LoRa SX1278 (433 MHz), status LEDs | Pairs with a phone as `PocketComm_Transmitter`, reads each message and broadcasts it over LoRa |
| **Gateway** (`PocketCommReceiver/Receiver`) | ESP32, LoRa SX1278 (433 MHz), status LEDs | Listens for LoRa packets and writes each one to Firebase Realtime Database |

Status LEDs show power, phone connected and transmit on the sender, and LoRa receive and Wi-Fi connected on the gateway. Pins for a GPS module and an OLED display are already reserved for the next version.

**Wiring (both nodes):** SX1278 `SCK 18 · MISO 19 · MOSI 23 · NSS 5 · RST 14 · DIO0 26`

## Setup

1. **Firebase:** create a project with a Realtime Database and enable anonymous sign-in.
2. **Gateway credentials:** copy `secrets.example.h` to `secrets.h` in the receiver folder and fill in your Wi-Fi name, password, Firebase API key and database URL. `secrets.h` is git-ignored.
3. **Flash the boards** with the Arduino IDE (libraries: `LoRa` by Sandeep Mistry, `Firebase ESP Client`): `Transmitter.ino` to the sender and `Receiver.ino` to the gateway.
4. **Dashboard:** set the `firebaseConfig` in `dashboard.html` to your own project's web config, then open it in a browser.
5. **Test:** pair your phone with `PocketComm_Transmitter` using any Bluetooth serial terminal app, send `Help me`, and watch it appear on the dashboard.

## Security notes

- Keep Wi-Fi and Firebase credentials out of source code (see `secrets.example.h`).
- Lock down the Realtime Database with security rules, so only authenticated devices can write and only the dashboard can read.

## Roadmap

- [ ] GPS coordinates attached to every SOS message
- [ ] On-device OLED status screen
- [ ] Multi-hop relaying between nodes (mesh)
- [ ] Acknowledgements back to the sender's phone
