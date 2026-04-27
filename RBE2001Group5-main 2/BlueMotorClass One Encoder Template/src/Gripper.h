#ifndef GRIPPER_H
#define GRIPPER_H

#include <Arduino.h>
#include <Servo.h>

class Gripper
{
private:
    // Most open position of the gripper
    int minPot;

    // Most closed position of the gripper
    int maxPot;

    // The range of the potentiometer in terms of analogRead values
    const int potRange;

    // The pin the potentiometer is connected to
    int potPin;

    // The pin the servo is connected to
    int servoPin;

    // Whether the gripper has been homed or not
    bool homed;

    bool initialized;

public:
    Gripper(const int potPin, const int servoPin);

   //initialize the gripper in setup 
    void init();

    // Set the effort/speed of the gripper servo
    int setEffort(int effort);
    void openTime();
    void closeTime();


    // Returns the gripper's current position from the potentiometer on a scale of 0-100
    // where 0 is fully open and 100 is fully closed
    int readPosition();

    // Move the gripper to the desired position percentage wise where 0 is fully open and 100 is fully closed
    void goToPosition(int position);

    // Checks if the gripper is homed
    bool isHomed();

    // Home the gripper
    void home();

    //return the servo pin (for debugging purposes)
    int getServoPin();

    //return if attached to servo (for debugging purposes)
    bool isAttached();

    //return the last sent microseconds (for debugging purposes)
    int getMicroseconds();

    //print debugging info
    void debug();

    void open();
};

#endif
