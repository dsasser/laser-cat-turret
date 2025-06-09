#include "Arduino.h"
#include "ServoEasing.hpp"
#include "PinDefinitionsAndMore.h"

// Requires ServoEasing library.
// https://github.com/ArminJo/ServoEasing
// This code is mostly from the CatMover example in the ServoEasing library.

const int HORIZONTAL_SERVO_PIN = SERVO1_PIN;
const int VERTICAL_SERVO_PIN = SERVO2_PIN;
const int LASER_POWER_PIN = 11;

// Define servo max and min ranges.
struct ServoControlStruct {
  int minDegree;
  int maxDegree;
};
ServoControlStruct ServoHorizontalControl;
ServoControlStruct ServoVerticalControl;

// Define servos using ServoEasing library.
ServoEasing ServoHorizontal;
ServoEasing ServoVertical;

// This values helps mounting the pan / tilt housing.
#define START_DEGREE_VALUE 40

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);

  // Initialize the digital pin as an output.
  pinMode(LASER_POWER_PIN, OUTPUT);
  digitalWrite(LASER_POWER_PIN, HIGH);

   // Debug.
   if (LOCAL_DEBUG) {
    ServoVertical.attach(VERTICAL_SERVO_PIN);
    ServoHorizontal.attach(HORIZONTAL_SERVO_PIN);
    ServoVertical.write(120);
    ServoHorizontal.write(10);
    return;
   }
  // End debug.

  // Attach horizontal servo to pins and set servos to start position.
  Serial.print(F("Attach horizontal servo at pin"));
  Serial.println(HORIZONTAL_SERVO_PIN);
  if (ServoHorizontal.attach(HORIZONTAL_SERVO_PIN, START_DEGREE_VALUE) == INVALID_SERVO) {
    Serial.println(F("Error attaching servo"));
  }

  // Attach horizontal servo to pins and set servos to start position.
  Serial.print(F("Attach vertical servo at pin"));
  Serial.println(VERTICAL_SERVO_PIN);
  if (ServoVertical.attach(VERTICAL_SERVO_PIN, START_DEGREE_VALUE) == INVALID_SERVO) {
    Serial.println(F("Error attaching servo"));
  }

  /*
  * Set the border of the servo/ laser range.
  * This of course depends on the orientation of the pan/tilt mounting.
  */
  ServoHorizontalControl.minDegree = SERVO1_MIN_DEGREE;
  ServoHorizontalControl.maxDegree = SERVO1_MAX_DEGREE;
  ServoVerticalControl.minDegree = SERVO2_MIN_DEGREE;
  ServoVerticalControl.maxDegree = SERVO2_MAX_DEGREE;

  // This delay helps mounting the pan / tilt housing.
  delay(4000); 

  // Show border of area which can be reached by laser.
  Serial.println(F("Mark border of area and then do auto move."));
  ServoHorizontal.write(ServoHorizontalControl.minDegree);
  ServoVertical.write(ServoVerticalControl.minDegree);
  delay(500);
  ServoHorizontal.easeTo(ServoHorizontalControl.maxDegree, 50);
  ServoVertical.easeTo(ServoVerticalControl.maxDegree, 50);
  ServoHorizontal.easeTo(ServoHorizontalControl.minDegree, 50);
  ServoVertical.easeTo(ServoVerticalControl.minDegree, 50);
}

// Get new different angle at random.
uint8_t getRandomAngleValue(ServoControlStruct *aServoControlStruct, ServoEasing *aServoEasing) {
  uint8_t tNewTargetAngle;
  do {
      tNewTargetAngle = random(aServoControlStruct->minDegree, aServoControlStruct->maxDegree);
  } while (tNewTargetAngle == aServoEasing->MicrosecondsOrUnitsToDegree(aServoEasing->mLastTargetMicrosecondsOrUnits)); // do not accept current angle as new value
  return tNewTargetAngle;
}

void loop() {
 if (!ServoHorizontal.isMoving()) {
    Serial.println("Servo is not moving, pick another angle.");
    delay(random(500));
    uint8_t tNewHorizontal = getRandomAngleValue(&ServoHorizontalControl, &ServoHorizontal);
    uint8_t tNewVertical = getRandomAngleValue(&ServoVerticalControl, &ServoVertical);
    int tSpeed = random(10, 150);

    Serial.print(F("Move to horizontal="));
    Serial.print(tNewHorizontal);
    Serial.print(F(" vertical="));
    Serial.print(tNewVertical);
    Serial.print(F(" speed="));
    Serial.println(tSpeed);
    ServoHorizontal.setEaseTo(tNewHorizontal, tSpeed);
    ServoVertical.setEaseTo(tNewVertical, tSpeed);
    synchronizeAllServosAndStartInterrupt();
    } else {
      // Do anything else.
    }
}
