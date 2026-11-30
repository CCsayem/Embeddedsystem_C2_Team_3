// C++ code
    
// ARDUINO 2 - SLAVE PEDESTRIAN LIGHT
 
const int PED_RED = 11;
const int PED_GREEN = 9;

String command = "";

void setup() {

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  // Communication with Master Arduino
  Serial.begin(9600);

  // Initial pedestrian condition
  digitalWrite(PED_RED, HIGH);
  digitalWrite(PED_GREEN, LOW);
}

void loop() {

  // Check whether Master has sent instructions
  if (Serial.available() > 0) {

    command = Serial.readStringUntil('\n');

    command.trim();

    // PROCESS MASTER INSTRUCTIONS

    if (command == "WALK") {

      // Allow pedestrians to cross
      digitalWrite(PED_RED, LOW);
      digitalWrite(PED_GREEN, HIGH);

    }

    else if (command == "STOP") {

      // Stop pedestrians
      digitalWrite(PED_GREEN, LOW);
      digitalWrite(PED_RED, HIGH);

    }

  }

}