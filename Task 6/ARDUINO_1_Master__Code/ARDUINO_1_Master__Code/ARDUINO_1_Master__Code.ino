// ===== MCU 1 (MAIN): Pedestrian lights + push button =====
// Wiring: MCU1 TX (pin 1) -> MCU2 RX (pin 0)
//         MCU1 RX (pin 0) <- MCU2 TX (pin 1)
//         GND -> GND
// Debug: onboard LED (pin 13) blinks when the button is pressed and 'P' is sent

// Pedestrian traffic lights
const int pedGreenLED = 11;
const int pedRedLED   = 12;

// Pedestrian button (wired between pin 2 and GND)
const int buttonPin = 2;

// Debug LED
const int debugLED = 13;

bool lastButtonState = HIGH;

void setup() {
  pinMode(pedGreenLED, OUTPUT);
  pinMode(pedRedLED, OUTPUT);
  pinMode(debugLED, OUTPUT);

  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);

  // Start with pedestrian red
  digitalWrite(pedGreenLED, LOW);
  digitalWrite(pedRedLED, HIGH);
}

void loop() {

  // 1) Button pressed -> send 'P' to traffic light MCU
  bool currentButtonState = digitalRead(buttonPin);
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    Serial.write('P');
    digitalWrite(debugLED, HIGH);   // debug: button seen, P sent
    delay(200);
    digitalWrite(debugLED, LOW);
  }
  lastButtonState = currentButtonState;

  // 2) Read message from traffic light MCU
  if (Serial.available() > 0) {
    char msg = Serial.read();

    if (msg == 'W') {          // W = Walk (cars are red)
      digitalWrite(pedGreenLED, HIGH);
      digitalWrite(pedRedLED, LOW);
    }
    else if (msg == 'S') {     // S = Stop
      digitalWrite(pedGreenLED, LOW);
      digitalWrite(pedRedLED, HIGH);
    }
  }
}
