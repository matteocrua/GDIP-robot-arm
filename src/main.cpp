/* 
  GDIP key fetcher project using lynx motion AL5D robot arm, 
  with PCA9685 and an arduino uno.
  
  This robot will use an AI model to interact with the user and take commands 
  to move the robot arm to fetch a key from a key holder.

  The robot arm has 5 joints;
    joint 0: base
    joint 1: shoulder
    joint 2: elbow
    joint 3: wrist

  Joint lengths:
    base height = 90,
    l1 (J1 - J2) = 147,
    l2 (J2 - J3) = 182.5,
    l3 (J3 - end effector) = 50

  1500us is the neutral position for all joints, and 600u is the minimum and 2400u is the maximum.
  
  The robots starting position will face the key holder, 
  and move to the right to place the key on the desk. 
  The robot will then return to its starting position.
*/

// Header files
#include "main.h"

void setup() {
  pinMode(OE_PIN, OUTPUT); // set pin 7 as on/off for the servos
  digitalWrite(OE_PIN, HIGH); // turn off motors at start
  // set baud rate for serial communication
  Serial.begin(115200);
  pinMode(8, OUTPUT); // set pin 8 as output for the electromagnet

  // initialize the PWM driver and set the frequency for the servos
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);
  delay(10); // wait for the PWM driver to initialize
  
  // set the initial position of the robot arm to the starting position
  setServoAngle(CH_BASE, BASE_OFFSET);
  setServoAngle(CH_J1, OFFSET[0]*DIR[0]);
  setServoAngle(CH_J2, OFFSET[1]*DIR[1]);
  setServoAngle(CH_J3, OFFSET[2]*DIR[2]);

  delay(1000); // wait for 1s
  moveTo(250, 120, 0); // face user starting position
  digitalWrite(8, HIGH); // turn off electromagnet
  digitalWrite(OE_PIN, LOW); // turn on servos
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();

    if (line.startsWith("KEY:")) {
      int keyID = line.substring(4).toInt();

      if (keyID < 1 || keyID > 3) {
        Serial.println("ERROR: invalid key ID");
        return;
      }

      if (collectKey(keyID)) {
        Serial.println("DONE");
      } else {
        Serial.println("ERROR: move failed");
      }
    }
  }
}