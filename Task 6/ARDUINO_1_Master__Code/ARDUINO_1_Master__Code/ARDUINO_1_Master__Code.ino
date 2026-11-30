   
// ARDUINO 1 - MASTER TRAFFIC LIGHT
 
const int RED = 13;
const int YELLOW = 12;
const int GREEN = 11;

void setup() {

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  // Serial communication with Arduino 2
  Serial.begin(9600);

  // Initial safe condition
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

  delay(2000);

  // Tell pedestrian Arduino to STOP
  Serial.println("STOP");
}

void loop() {

  // STEP 1: VEHICLES GREEN
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);

  delay(5000);

  // STEP 2: VEHICLES YELLOW
  digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, HIGH);

  delay(2000);

  // STEP 3: VEHICLES RED
  digitalWrite(YELLOW, LOW);
  digitalWrite(RED, HIGH);

  delay(1000);

  // STEP 4: SEND WALK COMMAND
  Serial.println("WALK");

  // Keep vehicle RED while pedestrians cross
  delay(5000);

  // STEP 5: SEND STOP COMMAND
  Serial.println("STOP");

  delay(2000);

}