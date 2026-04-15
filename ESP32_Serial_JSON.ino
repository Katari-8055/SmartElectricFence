// --- Pin Map ---
const int FENCE_PIN = 34;   // The analog wire loop
const int VIB_PIN   = 27;   // The HW-072 Digital Output
const int RED_LED   = 25;   // Alarm LED
const int BUZZER    = 26;   // Alarm Buzzer

// --- Thresholds ---
// ADC is 0-4095. 3.3V should be near 4095.
const int CUT_THRESHOLD = 1500; 

bool manualSilence = false; // Flag to silence buzzer from app

void setup() {
  Serial.begin(115200);

  // Set pin modes
  pinMode(FENCE_PIN, INPUT);
  pinMode(VIB_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  delay(1000); // Let sensors stabilize
}

void loop() {
  // 1. Read the sensors
  int fenceAnalog = analogRead(FENCE_PIN);
  int vibStatus   = digitalRead(VIB_PIN); // HW-072: HIGH means vibration

  // 2. Logic Check
  bool wireIsCut = (fenceAnalog < CUT_THRESHOLD);
  bool isShaking = (vibStatus == HIGH); 

  // Check for incoming commands from the Serial bridge
  while (Serial.available() > 0) {
    char c = Serial.read();
    static String incomingCommand = "";
    if (c == '\n' || c == '\r') {
      if (incomingCommand.length() > 0) {
        incomingCommand.trim();
        if (incomingCommand == "RESET") {
          manualSilence = true;
        }
        incomingCommand = "";
      }
    } else {
      incomingCommand += c;
    }
  }

  String stringStatus = "SAFE";

  // 3. Action
  if (wireIsCut || isShaking) {
    stringStatus = "ALERT";
    triggerAlarm();
  } else {
    stringStatus = "SAFE";
    manualSilence = false; // Reset the silence flag when situation is safe
    systemSecure();
  }

  // 4. PRINT JSON DIRECTLY TO SERIAL CONNECTION FOR THE PC TO READ
  Serial.print("{\"fenceValue\":");
  Serial.print(fenceAnalog);
  Serial.print(", \"vibration\":");
  Serial.print(vibStatus);
  Serial.print(", \"status\":\"");
  Serial.print(stringStatus);
  Serial.print("\", \"resetReceived\":");
  Serial.print(manualSilence ? "true" : "false");
  Serial.println("}");

  delay(100); // Faster sampling for vibration detection
}

void triggerAlarm() {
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
