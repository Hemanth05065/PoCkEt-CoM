INSTRUCTIONS FOR POCKET COMM

STEP 1: HARDWARE
1. Open the "PocketCommSender" folder in Arduino IDE. 
2. Upload "PocketCommSender.ino" to your first ESP32.
3. Open the "PocketCommReceiver" folder in Arduino IDE.
4. Edit the WIFI_SSID, PASSWORD, API_KEY, and DATABASE_URL lines.
5. Upload "PocketCommReceiver.ino" to your second ESP32.

STEP 2: WEB DASHBOARD
1. Open "dashboard.html" in Notepad or VS Code.
2. Paste your "firebaseConfig" (from the Firebase Console) into the script section where indicated.
3. Save the file.
4. Double-click "dashboard.html" to open it in Chrome/Edge.

STEP 3: TEST
1. Power up both ESP32s.
2. Connect your phone via Bluetooth to "PocketComm_Sender".
3. Send "Help me" from your phone.
4. Watch it appear on the dashboard.html screen!