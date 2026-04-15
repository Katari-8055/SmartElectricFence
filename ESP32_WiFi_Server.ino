#include <WiFi.h>
#include <WebServer.h>

// --- WiFi Credentials ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Web Server on port 80 ---
WebServer server(80);

// --- Pin Map ---
const int FENCE_PIN = 34;   // The analog wire loop
const int VIB_PIN   = 27;   // The HW-072 Digital Output
const int RED_LED   = 25;   // Alarm LED
const int BUZZER    = 26;   // Alarm Buzzer

// --- Thresholds ---
// ADC is 0-4095. 3.3V should be near 4095.
const int CUT_THRESHOLD = 1500; 

// Global variables to store current state
int currentFenceAnalog = 0;
int currentVibStatus = 0;
String currentStatus = "SAFE";
bool manualSilence = false; // Flag to silence buzzer from app

void setup() {
  Serial.begin(115200);

  // Set pin modes
  pinMode(FENCE_PIN, INPUT);
  pinMode(VIB_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println("System Booting...");
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP()); 
  // ^^^ ENTER THIS IP ADDRESS INTO THE MOBILE APP SETTINGS ^^^

  // Setup Web Server Route
  server.on("/status", HTTP_GET, []() {
    // Send CORS headers (optional but helpful)
    server.sendHeader("Access-Control-Allow-Origin", "*");
    
    // Create the JSON payload
    // Example: {"fenceValue": 1234, "vibration": 0, "status": "SAFE"}
    String jsonResponse = "{";
    jsonResponse += "\"fenceValue\":" + String(currentFenceAnalog) + ",";
    jsonResponse += "\"vibration\":" + String(currentVibStatus) + ",";
    jsonResponse += "\"status\":\"" + currentStatus + "\"";
    jsonResponse += "}";

    server.send(200, "application/json", jsonResponse);
  });

  server.on("/reset-alarm", HTTP_GET, []() {
    manualSilence = true;
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "text/plain", "ALARM_SILENCED");
    Serial.println("Siren silenced remotely!");
  });

  // Start the server
  server.begin();
  Serial.println("HTTP Server started on /status");

  delay(1000); // Let sensors stabilize
}

void loop() {
  // Always handle incoming web requests first
  server.handleClient();

  // 1. Read the sensors
  currentFenceAnalog = analogRead(FENCE_PIN);
  currentVibStatus   = digitalRead(VIB_PIN); // HW-072: HIGH means vibration

  // 2. Logic Check
  bool wireIsCut = (currentFenceAnalog < CUT_THRESHOLD);
  bool isShaking = (currentVibStatus == HIGH); 

  // 3. Action
  if (wireIsCut || isShaking) {
    currentStatus = "ALERT";
    triggerAlarm(wireIsCut, isShaking, currentFenceAnalog);
  } else {
    currentStatus = "SAFE";
    manualSilence = false; // Reset the silence flag when situation is safe
    systemSecure();
  }

  // To prevent the Serial Monitor from locking up, only print occasionally or print carefully.
  // Delay 100ms is standard for loop, web server might be tiny bit delayed but it's okay for local.
  delay(100); 
}

void triggerAlarm(bool cut, bool vib, int val) {
  digitalWrite(RED_LED, HIGH);
  
  // Only play the buzzer if NOT manually silenced from the phone
  if (!manualSilence) {
    digitalWrite(BUZZER, HIGH);
  } else {
    digitalWrite(BUZZER, LOW); // Force off if flag is set
  }
}

void systemSecure() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}
