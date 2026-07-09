#include <Arduino.h>
#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// =====================================================
// SMART CHAIR POSTURE DETECTION SYSTEM
// ESP32 + 4 IR Sensors + Ultrasonic + Buzzer + Firestore
// =====================================================

// ---------------- WIFI CONFIGURATION ----------------
#define WIFI_SSID "chair"
#define WIFI_PASSWORD "12345678"

// -------------- FIREBASE CONFIGURATION --------------
#define API_KEY "AIzaSyDG3Xk7pdvI8dcMqNaWDspoRUR4--yf94k"
#define FIREBASE_PROJECT_ID "chairposture" 

// Firebase objects
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// ---------------- SENSOR PINS ----------------
#define IR1 13
#define IR2 12
#define IR3 14
#define IR4 27

#define TRIG_PIN 26
#define ECHO_PIN 25

#define BUZZER_PIN 33

// ---------------- LOGIC THRESHOLDS ----------------
#define PRESENCE_THRESHOLD 30 
#define BAD_POSTURE_THRESHOLD 7 
#define TOO_CLOSE_THRESHOLD 2 

// =====================================================
long duration;
float distance;

// Tracking states to optimize Firestore writes (Only updates on change)
bool last_IR1 = false;
bool last_IR2 = false;
bool last_IR3 = false;
bool last_IR4 = false;
int last_ultrasonic = -1;

// Function Prototype
float getDistance();
void tokenStatusCallback(TokenInfo info) {} // Silenced clean terminal logging

// =====================================================
void setup() {
  Serial.begin(115200);

  // Inputs
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);
  pinMode(ECHO_PIN, INPUT);

  // Outputs
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Buzzer Default State
  digitalWrite(BUZZER_PIN, LOW);

  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\n✅ WiFi Connected");

  // Firebase Configuration
  config.api_key = API_KEY;
  config.token_status_callback = tokenStatusCallback;

  // Anonymous Authentication
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("✅ Firebase Auth Success");
  } else {
    Serial.printf("❌ Auth Failed: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("🔥 Firebase Ready\n[SYSTEM START] Smart Chair Initialized.");
}

// =====================================================
void loop() {
  // STEP 1: GATHER ALL SENSOR DATA FIRST
  int s1 = digitalRead(IR1);
  int s2 = digitalRead(IR2);
  int s3 = digitalRead(IR3);
  int s4 = digitalRead(IR4);
  
  distance = getDistance();

  // STEP 2: COUNT ACTIVE IR SENSORS
  int detected = 0;
  if (s1 == LOW) detected++;
  if (s2 == LOW) detected++;
  if (s3 == LOW) detected++;
  if (s4 == LOW) detected++;

  // STEP 3: FIX ULTRASONIC HARDWARE BLIND SPOT
  if ((distance > PRESENCE_THRESHOLD || distance == 999) && detected == 4) {
      distance = 1.0; // Force distance to 1cm
  }

  // Convert sensor data to match Firebase expected schema values
  bool ir1_bool = (s1 == LOW);
  bool ir2_bool = (s2 == LOW);
  bool ir3_bool = (s3 == LOW);
  bool ir4_bool = (s4 == LOW);
  int current_distance_int = (int)distance; // Firebase holds integer value

  // STEP 4: PRINT IN COLUMNS FOR EASY DEBUGGING
  Serial.print("IR1: "); Serial.print(ir1_bool ? "HIT " : "MISS");
  Serial.print(" | IR2: "); Serial.print(ir2_bool ? "HIT " : "MISS");
  Serial.print(" | IR3: "); Serial.print(ir3_bool ? "HIT " : "MISS");
  Serial.print(" | IR4: "); Serial.print(ir4_bool ? "HIT " : "MISS");
  Serial.print(" || DIST: "); Serial.print(current_distance_int); Serial.println(" cm");

  // STEP 5: DECISION LOGIC
  // CASE 1: CHAIR EMPTY
  if (detected == 0 && (distance > PRESENCE_THRESHOLD || distance == 999)) {
    Serial.println("-> STATUS: no person sitting on chair\n");
    digitalWrite(BUZZER_PIN, LOW);
  }
  // CASE 2: PERSON NOT SITTING PROPERLY
  else if (detected < 4) {
    Serial.println("-> ALERT: Person NOT Sitting Properly (Missing IR coverage)\n");
    digitalWrite(BUZZER_PIN, HIGH);
  }
  // CASE 3: BACK POSTURE WRONG (TOO FAR FORWARD)
  else if (distance > BAD_POSTURE_THRESHOLD) {
    Serial.println("-> ALERT: Back Too Far - Bad Posture Detected!\n");
    digitalWrite(BUZZER_PIN, HIGH);
  }
  // CASE 4: LEANING ON BACKREST (TOO CLOSE)
  else if (distance < TOO_CLOSE_THRESHOLD) {
    Serial.println("-> ALERT: Leaning on Backrest (Take laga li) - Bad Posture Detected!\n");
    digitalWrite(BUZZER_PIN, HIGH);
  }
  // CASE 5: PERFECT POSTURE
  else {
    Serial.println("-> SUCCESS: Person Sitting Perfectly.\n");
    digitalWrite(BUZZER_PIN, LOW);
  }

  // STEP 6: SEND DATA TO FIRESTORE (Only on value change)
  if (Firebase.ready()) {
    if (ir1_bool != last_IR1 || ir2_bool != last_IR2 || ir3_bool != last_IR3 || ir4_bool != last_IR4 || current_distance_int != last_ultrasonic) {
      
      // Update our local tracking states
      last_IR1 = ir1_bool;
      last_IR2 = ir2_bool;
      last_IR3 = ir3_bool;
      last_IR4 = ir4_bool;
      last_ultrasonic = current_distance_int;

      FirebaseJson content;
      content.set("fields/IR_sensor1_value/booleanValue", ir1_bool);
      content.set("fields/IR_sensor2_value/booleanValue", ir2_bool);
      content.set("fields/IR_sensor3_value/booleanValue", ir3_bool);
      content.set("fields/IR_sensor4_value/booleanValue", ir4_bool);
      content.set("fields/ultrasonic_sensor/integerValue", current_distance_int);

      Serial.println("📡 Posture change detected! Syncing with Firestore...");
      
      if (Firebase.Firestore.patchDocument(
            &fbdo,
            FIREBASE_PROJECT_ID,
            "",
            "posture_data/realtime_data", // Path to document matching image structure
            content.raw(),
            "IR_sensor1_value,IR_sensor2_value,IR_sensor3_value,IR_sensor4_value,ultrasonic_sensor" // Fields mask
          )) {
        Serial.println("✅ Firebase Posture Data Synced Successfully\n");
      } else {
        Serial.print("❌ Firebase Patch Failed: ");
        Serial.println(fbdo.errorReason());
      }
    }
  }

  delay(500); 
}

// =====================================================
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if(duration == 0) {
    return 999; 
  }

  float dist = duration * 0.034 / 2;
  return dist;
}