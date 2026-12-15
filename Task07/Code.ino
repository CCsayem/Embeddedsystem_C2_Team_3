// HC-SR04 + IR obstacle sensor + red/green LEDs
// IR detects something -> GREEN on
// IR detects nothing   -> RED on

const int trigPin = 9;
const int echoPin = 10;
const int irPin = 7;
const int redLed = 11;
const int greenLed = 12;

// Most IR obstacle modules output LOW when something is detected.
// If your lights and text are reversed, change LOW to HIGH.
const int IR_DETECTED = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  digitalWrite(trigPin, LOW);
  Serial.println("HC-SR04 + IR + LED test started");
}

void loop() {
  // --- Ultrasonic sensor ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    Serial.print("Distance: no echo");
  } else {
    float distance = duration * 0.0343 / 2;
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.print(" cm");
  }

  // --- IR sensor and LEDs ---
  if (digitalRead(irPin) == IR_DETECTED) {
    digitalWrite(greenLed, HIGH);   // detected: green ON
    digitalWrite(redLed, LOW);
    Serial.println("  |  IR: Someone in front!  |  GREEN");
  } else {
    digitalWrite(greenLed, LOW);
    digitalWrite(redLed, HIGH);     // not detected: red ON
    Serial.println("  |  IR: Nobody  |  RED");
  }

  delay(200);
}
