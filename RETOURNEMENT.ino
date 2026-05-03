#include <Stepper.h>

const int stepsPerRevolution = 200;

// Broches L298 (IN1, IN2, IN3, IN4)
Stepper myStepper(stepsPerRevolution, 13, 11, 12, 10);

// Potentiomètre
int analogInputPin = A0;
int potValue = 0;
int lastPotValue = -1;

// Boutons
const int buttonForward = 2;
const int buttonReverse = 3;

// Enable L298
const int ENA = 9;
const int ENB = 8;

bool isForward = true;
bool lastDirection = true;

void setup() {
  Serial.begin(9600);

  pinMode(buttonForward, INPUT_PULLUP);
  pinMode(buttonReverse, INPUT_PULLUP);

  // Activation du L298
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  Serial.println("Systeme pret...");
}

void loop() {
  // Lecture potentiomètre
  potValue = analogRead(analogInputPin);

  // Conversion en vitesse
  int motorSpeed = map(potValue, 0, 1023, 0, 300);

  myStepper.setSpeed(motorSpeed);

  // Lecture boutons
  bool currentDirectionForward = digitalRead(buttonForward) == LOW;
  bool currentDirectionReverse = digitalRead(buttonReverse) == LOW;

  // Gestion direction
  if (currentDirectionForward && !currentDirectionReverse) {
    isForward = true;
  } 
  else if (!currentDirectionForward && currentDirectionReverse) {
    isForward = false;
  }

  // Mouvement moteur
  if (motorSpeed > 5) {  // éviter tremblement
    if (isForward) {
      myStepper.step(1);
    } else {
      myStepper.step(-1);
    }
  }

  // Debug série
  if (potValue != lastPotValue) {
    Serial.print("Pot: ");
    Serial.print(potValue);
    Serial.print(" | Speed: ");
    Serial.println(motorSpeed);
    lastPotValue = potValue;
  }

  if (isForward != lastDirection) {
    Serial.print("Direction: ");
    Serial.println(isForward ? "Forward" : "Reverse");
    lastDirection = isForward;
  }

  delay(10);
}