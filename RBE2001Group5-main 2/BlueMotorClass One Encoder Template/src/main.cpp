#include <Arduino.h>
#include <Romi32U4.h>
#include "BlueMotor.h"
#include "DiffDriveOdo.h"
#include "Gyro.h"
#include <Wire.h>
#include <Romi32U4Motors.h>
#include <LSM6.h>
#include "EmDash.h"
#include "Drivetrain.h"
#include "Gripper.h"
#include "Ultrasonic.h"
#include "Utils.h"

#define arrSize(arr) (sizeof(arr)/sizeof(arr[0]))
#define foreach(iterVar, arr) for(int iterVar=0; iterVar < arrSize(arr); iterVar++)

const int SERVO_PIN = 5;
const int POT_PIN = 18; // pin A4

BlueMotor motor;
Gripper gripper = Gripper(POT_PIN, SERVO_PIN);
//Drivetrain drivetrain;
//UltrasonicRangeFinder urf;

long timer20ms = millis();
long stateTimer = millis();

enum RobotState{
    REST = 0,
    PLACE_STAGING = 1,
    PLACE_45 = 2,
    PLACE_25 = 3,
};

RobotState currentState = REST;

void setState(RobotState newState){
    currentState = newState;
    stateTimer = millis();
}

//  Some general code notes: EmDash is a custom dashboard system written using PyQT that lets us live-tune variables
//      as well as graph serial-plotter formatted output from the robot

void setup()
{
  Serial.begin(115200); //start serial connection at 115200 baud
  motor.setup(); //init motor and gripper
  motor.reset();
  gripper.init();

  delay(1500);

//  gripper.home();

//  drivetrain.init();
//  urf.init(20);

}

void updateTelem(){ //update telemetry and motor, do this intermittently for faster PID, etc.
    if(millis()-timer20ms > 20){ //run update loop as fast as possible but if we run serial too fast we fill buffer
        motor.update();


        timer20ms = millis();

        Serial.print("bluePos:");
        Serial.print(String(motor.getPosition())); //output blue motor position

        Serial.print(",");
        Serial.print("T:");
        Serial.print(String(configVar("Target"))); //print this too so EmDash graphs can show how close we get to target

        Serial.print(",");
        Serial.print("motorPow:");
        Serial.print(String(motor.lastEffort));
        Serial.println();
    }
}

void loop()
{

    updateDash(); //check if new configVars have been received from EmDash
//    drivetrain.update();

    if(int(configVar("stateCtrl"))){ //check if command has been recieved to start moving
        setState((RobotState) int(configVar("state")));
    }else{
        setState(REST);
    }

//    motor.moveToAdvanced(lerp(configVar("Target"), 0, -72, -1170, 0));
//    gripper.setEffort(configVar("gripperTarget"));

    //TODO make non-blocking
    switch(currentState){ //choose which state we want to execute. currently blocking because of gripper electrical issues
        case REST:
            break;
        case PLACE_STAGING:
            motor.setEffort(0);
            gripper.openTime(); // open gripper, then close on aluminium plate
            gripper.closeTime();
            delay(1000); // lift, then back down
            while(!motor.moveToAdvanced(lerp(0, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            while(!motor.moveToAdvanced(lerp(-70, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            delay(1000);
            gripper.openTime(); // put plate back on staging platform
            setConfigVar("stateCtrl", 0); //reset so we don't immediately do state again
            setState(REST);
            break;
        case PLACE_45:
            while(!motor.moveToAdvanced(lerp(11, 0, -72, -1170, 0))){updateTelem();} //move up to 45 degree position
            motor.setEffort(0);
            gripper.openTime(); //open, drive, then grab aluminium plate
            delay(2000);
            gripper.closeTime();
            while(!motor.moveToAdvanced(lerp(45, 0, -72, -1170, 0))){updateTelem();} //lever plate slightly up and off hooks
            motor.setEffort(0);
            delay(2500);
            while(!motor.moveToAdvanced(lerp(11, 0, -72, -1170, 0))){updateTelem();} //move back to place
            motor.setEffort(0);
            delay(1000);
            gripper.openTime(); //place plate back on staging platform
            setConfigVar("stateCtrl", 0); //reset so we don't immediately do state again
            setState(REST);
            break;
        case PLACE_25:
            //same as PLACE_45, just with slightly different positions
            while(!motor.moveToAdvanced(lerp(50, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            gripper.openTime();
            delay(2000);
            gripper.closeTime();
            while(!motor.moveToAdvanced(lerp(35, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            delay(2000);
            while(!motor.moveToAdvanced(lerp(45, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            delay(1000);
            while(!motor.moveToAdvanced(lerp(60, 0, -72, -1170, 0))){updateTelem();}
            motor.setEffort(0);
            gripper.openTime();
            while(!motor.moveToAdvanced(lerp(70, 0, -72, -1170, 0))){updateTelem();};
            motor.setEffort(0);
            setConfigVar("stateCtrl", 0); //reset so we don't immediately do state again
            setState(REST);
            break;
    }

    updateTelem();


}