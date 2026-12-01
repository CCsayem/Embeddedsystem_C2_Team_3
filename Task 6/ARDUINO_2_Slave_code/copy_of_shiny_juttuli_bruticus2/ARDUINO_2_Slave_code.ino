// ===== MCU 2: Car traffic lights =====
// Wiring: MCU2 TX (pin 1) -> MCU1 RX (pin 0)
//         MCU2 RX (pin 0) <- MCU1 TX (pin 1)
//         GND -> GND

// Car traffic lights
const int greenLED  = 7;
const int yellowLED = 5;
const int redLED    = 6;

const unsigned long GREEN_TIME         = 5000;  // 5 s
const unsigned long YELLOW_AFTER_GREEN = 2000;  // 2 s
const unsigned long RED_TIME           = 5000;  // 5 s (no pedestrian)
const unsigned long RED_TIME_PED       = 9000;  // 9 s (with pedestrian)
const unsigned long YELLOW_AFTER_RED   = 2000;  // 2 s
const unsigned long PED_CLEAR_TIME     = 2000;  // 2 s all-red before and after pedestrian green
// Pedestrian green = 9 s - 2 s - 2 s = 5 s

int state = 1;  // 1 = Green, 2 = Yellow, 3 = Red, 4 = Yellow

unsigned long startTime = 0;

bool pedestrianRequest = false;  // button was pressed
bool walkThisCycle     = false;  // this red phase has pedestrian green
bool pedGreenOn        = false;  // pedestrian green is currently on

void setup() {
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  Serial.begin(9600);

  startTime = millis();
}

void loop() {

  // Read request from main MCU
  if (Serial.available() > 0) {
    char msg = Serial.read();
    if (msg == 'P') {
      pedestrianRequest = true;
    }
  }

  switch (state) {

    case 1:  // Green ON
      digitalWrite(greenLED, HIGH);
      digitalWrite(yellowLED, LOW);
      digitalWrite(redLED, LOW);

      if (millis() - startTime >= GREEN_TIME) {
        state = 2;
        startTime = millis();
      }
      break;

    case 2:  // Yellow ON after Green
      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, HIGH);
      digitalWrite(redLED, LOW);

      if (millis() - startTime >= YELLOW_AFTER_GREEN) {
        walkThisCycle = pedestrianRequest;  // decide once at start of red
        pedestrianRequest = false;
        state = 3;
        startTime = millis();
      }
      break;

    case 3: {  // Red ON
      unsigned long elapsed = millis() - startTime;

      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, LOW);
      digitalWrite(redLED, HIGH);

      if (walkThisCycle) {
        // Start pedestrian green after 2 s all-red
        if (!pedGreenOn && elapsed >= PED_CLEAR_TIME &&
            elapsed < RED_TIME_PED - PED_CLEAR_TIME) {
          Serial.write('W');
          pedGreenOn = true;
        }
        // Stop pedestrian green 2 s before red ends
        if (pedGreenOn && elapsed >= RED_TIME_PED - PED_CLEAR_TIME) {
          Serial.write('S');
          pedGreenOn = false;
        }
        if (elapsed >= RED_TIME_PED) {
          walkThisCycle = false;
          state = 4;
          startTime = millis();
        }
      }
      else {
        if (elapsed >= RED_TIME) {
          state = 4;
          startTime = millis();
        }
      }
      break;
    }

    case 4:  // Yellow ON after Red
      digitalWrite(greenLED, LOW);
      digitalWrite(yellowLED, HIGH);
      digitalWrite(redLED, LOW);

      if (millis() - startTime >= YELLOW_AFTER_RED) {
        state = 1;
        startTime = millis();
      }
      break;
  }
}
