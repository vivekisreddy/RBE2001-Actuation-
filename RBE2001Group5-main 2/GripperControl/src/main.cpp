#include <Arduino.h>
#include <Romi32U4.h>
#include "gripper.h"

const int SERVO_PIN = 5;
const int POT_PIN = 18; // pin A0

Gripper gripper(POT_PIN, SERVO_PIN);


Romi32U4ButtonA buttonA;
Romi32U4ButtonB buttonB;
Romi32U4ButtonC buttonC;


void setup()
{
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("Initialized");
  gripper.init();

}

void loop()
{
  // put your main code here, to run repeatedly:
  if (Serial.available())
  {
    String command = Serial.readStringUntil('\n');
    if (command.startsWith("home"))
    {
      Serial.println("Homing gripper");
      gripper.home();
    }
    else if (command.startsWith("setEffort"))
    {
      // Get the effort from the command
      int effort = command.substring(9).toInt();
      Serial.println("Effort input: " + String(effort));
      Serial.println(gripper.setEffort(effort));
      Serial.println("Setting effort to " + String(effort));
    }
    else if(command.startsWith("debug")){
      gripper.debug();

      Serial.println();
    }else if(command.startsWith("moveTo")){
      int position = command.substring(6).toInt();
      gripper.goToPosition(position);
    }
  }



  if(buttonA.getSingleDebouncedRelease()){
    gripper.home();
  }

  if(buttonB.getSingleDebouncedRelease()){
    gripper.goToPosition(30);
  }

  if(buttonC.getSingleDebouncedRelease()){
    Serial.println("Grabbing solar pannel");
    Serial.println(gripper.closeOnObject());
    Serial.println("Done grabbing solar pannel");
  }

}
