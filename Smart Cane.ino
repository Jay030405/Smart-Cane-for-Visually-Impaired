// --- Pin Definitions ---
#define TRIG_PIN 2
#define ECHO_PIN 3
#define WATER_SENSOR A0
#define VIBRATION_PIN 9
#define BUZZER_PIN 10

// --- Distance Thresholds (in cm) ---
#define CLOSE_DISTANCE 20     // very near obstacle
#define MEDIUM_DISTANCE 50    // medium obstacle
#define FAR_DISTANCE 100      // far obstacle

// --- Water Threshold ---
#define WATER_THRESHOLD 500   // adjust according to your water sensor readings

// --- Function: Measure distance using ultrasonic ---
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2; // cm
  return distance;
}

// --- Setup ---
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(WATER_SENSOR, INPUT);
  pinMode(VIBRATION_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
}

// --- Helper Functions for Feedback ---
void vibratePattern(int pattern) {
  switch (pattern) {
    case 1: // Far object: slow pulse
      digitalWrite(VIBRATION_PIN, HIGH);
      delay(300);
      digitalWrite(VIBRATION_PIN, LOW);
      delay(300);
      break;
    case 2: // Medium object: faster pulse
      digitalWrite(VIBRATION_PIN, HIGH);
      delay(150);
      digitalWrite(VIBRATION_PIN, LOW);
      delay(150);
      break;
    case 3: // Close object: continuous vibration
      digitalWrite(VIBRATION_PIN, HIGH);
      delay(500);
      break;
    default:
      digitalWrite(VIBRATION_PIN, LOW);
  }
}

void buzzerTone(int type) {
  switch (type) {
    case 1: // Water detected → high pitch
      tone(BUZZER_PIN, 2000, 200);
      break;
    case 2: // Obstacle medium distance → medium pitch
      tone(BUZZER_PIN, 1000, 150);
      break;
    case 3: // Obstacle close → low pitch
      tone(BUZZER_PIN, 500, 300);
      break;
    default:
      noTone(BUZZER_PIN);
  }
}

// --- Main Loop ---
void loop() {
  long distance = getDistance();
  int waterValue = analogRead(WATER_SENSOR);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Water: ");
  Serial.println(waterValue);

  // --- Obstacle Detection ---
  if (distance > 0 && distance <= CLOSE_DISTANCE) {
    vibratePattern(3);  // strong vibration
    buzzerTone(3);      // low tone
  }
  else if (distance > CLOSE_DISTANCE && distance <= MEDIUM_DISTANCE) {
    vibratePattern(2);
    buzzerTone(2);
  }
  else if (distance > MEDIUM_DISTANCE && distance <= FAR_DISTANCE) {
    vibratePattern(1);
    buzzerTone(0);  // no buzzer for far
  }
  else {
    digitalWrite(VIBRATION_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  // --- Water Detection ---
  if (waterValue > WATER_THRESHOLD) {
    buzzerTone(1); // water alert
    digitalWrite(VIBRATION_PIN, HIGH); // also vibrate
    delay(500);
  }

  delay(50);
}