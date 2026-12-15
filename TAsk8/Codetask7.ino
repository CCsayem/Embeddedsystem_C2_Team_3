// Task 7: Ultrasonic Speedometer

// ---- Pins (change to match your wiring) ----
const int TRIG_PIN   = 12;
const int ECHO_PIN   = 11;
const int RED_LED    = 6;
const int YELLOW_LED = 5;
const int GREEN_LED  = 7;

// ---- Settings ----
const unsigned long INTERVAL = 100;   // measure every 100 ms
const float YELLOW_LIMIT = 20.0;      // cm/s
const float RED_LIMIT    = 30.0;      // cm/s
const int   NUM_VALUES   = 5;         // average of the last 5 values

// ---- Variables ----
float speeds[NUM_VALUES] = {0};
int speedIndex = 0;

float d1 = 0;                 // previous distance
unsigned long t1 = 0;         // time of previous distance
bool hasPrevious = false;

unsigned long lastMeasure = 0;
int missedEchoes = 0;
bool pedestrianStayRed = false;

// Returns the distance in cm, or -1 if there is no echo
float measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;   // speed of sound: 0.0343 cm/us
}

// Saves the new speed and returns the average of the last 5
float averageSpeed(float newSpeed) {
  speeds[speedIndex] = newSpeed;
  speedIndex = (speedIndex + 1) % NUM_VALUES;

  float sum = 0;
  for (int i = 0; i < NUM_VALUES; i++) {
    sum += speeds[i];
  }
  return sum / NUM_VALUES;
}

void showSpeed(float speed) {
  bool red    = speed > RED_LIMIT;
  bool yellow = speed >= YELLOW_LIMIT && !red;
  bool green  = speed < YELLOW_LIMIT;

  digitalWrite(RED_LED, red);
  digitalWrite(YELLOW_LED, yellow);
  digitalWrite(GREEN_LED, green);

  pedestrianStayRed = red;    // car too fast: pedestrians must wait
}

void resetMeasurement() {
  for (int i = 0; i < NUM_VALUES; i++) speeds[i] = 0;
  hasPrevious = false;
  showSpeed(0);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  showSpeed(0);
}

void loop() {
  if (millis() - lastMeasure < INTERVAL) return;
  lastMeasure = millis();

  unsigned long t2 = millis();
  float d2 = measureDistance();

  if (d2 < 0) {                       // no echo received
    Serial.println("No echo");
    missedEchoes++;
    if (missedEchoes >= 5) resetMeasurement();   // car is gone
    return;
  }
  missedEchoes = 0;

  if (hasPrevious) {
    float dt = (t2 - t1) / 1000.0;    // ms -> s
    float speed = (d1 - d2) / dt;     // formula from the slide
    float avg = averageSpeed(speed);

    showSpeed(avg);

    Serial.print("Distance: ");
    Serial.print(d2, 1);
    Serial.print(" cm   Speed: ");
    Serial.print(avg, 1);
    Serial.print(" cm/s   Pedestrian: ");
    Serial.println(pedestrianStayRed ? "STAY RED" : "free");
  }

  d1 = d2;
  t1 = t2;
  hasPrevious = true;
}
