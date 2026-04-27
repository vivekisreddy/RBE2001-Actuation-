#include <Arduino.h>
#include <Servo.h>
#include <Romi32U4.h>


//Globals
//Angle positions are shifted but still move the servo to the correct position relative to the base
float S1pos1 = 80; // 30deg
float S1pos2 = 140; // 90deg
float S2pos1 = 100;  //-15deg
float S2pos2 = 25;   //-90deg
const float steps = 1000;
const int delayTime = 10;

// Servo library only works from 0 to 180 degrees, so we need to map our angles to that range
Servo myservo1;
Servo myservo2;
Romi32U4ButtonA buttonA;

void setup()
{
  myservo1.attach(6);
  myservo2.attach(13);
  myservo1.write(S1pos1);
  myservo2.write(S2pos1);
  Serial.begin(9600);
}



// return a angle between two positions, positive or netagive, based on the current step out of the total steps
// pos1: starting position
// pos2: ending position
// steps: total number of steps
// step: current step
int sweep(float pos1, float pos2, float steps, float step)
{
  //calculate the difference between the two positions
  float diff = abs(pos2 - pos1);
  Serial.println("Diff " + String(diff));
  //calculate the angle for each step
  float angle = diff / steps;
  if(pos1 > pos2) {
    angle = -angle;
  }
  Serial.println("Angle " + String(angle));
  //calculate the current angle based on the current step
  float currentAngle = pos1 + (angle * step);
  Serial.println(currentAngle);
  //buttonA.waitForButton();
  //return the current angle
  return currentAngle;
  
}

void loop()
{

  const int steps = 100;
  buttonA.waitForButton();
  Serial.println("Button pressed");

  while (true)
  {
    Serial.println("At pos 1");
    // At pos 1, sweep to pos 2
    for (int i = 1; i < (int)steps; i++)
    {
      myservo1.write(sweep(S1pos1, S1pos2, steps, i));
      myservo2.write(sweep(S2pos1, S2pos2, steps, i));
      Serial.println(i);
      delay(delayTime);
    }

    Serial.println("At pos 2");
    // At pos 2, sweep back to pos 1
    for (int i = 1; i < (int)steps; i++)
    {
      myservo1.write(sweep(S1pos2, S1pos1, steps, i));
      myservo2.write(sweep(S2pos2, S2pos1, steps, i));
      delay(delayTime);
    }
  }
}
