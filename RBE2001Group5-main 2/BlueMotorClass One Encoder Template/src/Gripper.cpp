#include "gripper.h"
#include <Arduino.h>
//#include <Romi32U4.h>
#include "./Servos/servo32u4.h"

//Servo servo;
Servo32U4Pin5 servo;

Gripper::Gripper(const int potPin, const int servoPin) : minPot(-1), maxPot(0), potRange(1023), potPin(potPin), servoPin(servoPin), homed(false), initialized(false)
{
}

// initialize the gripper in setup
void Gripper::init()
{
    // FS90R servo has a range of 700-2300micro seconds: https://www.pololu.com/file/0J1867/FS90R.pdf
//    servo.attach(servoPin, 700, 2300);
    servo.attach();


    // Set servo to middle effort for no movement
    setEffort(0);

    // set the potentiometer's pin to analog input
    pinMode(potPin, INPUT);

    initialized = true;
}

// Set the effort/speed of the gripper servo on a scale of -100 to 100 where -100 is full speed open and 100 is full speed closed
// Returns the current power of the servo in microseconds after setting the effort
// Returns -1 if the gripper is not homed
// Returns -2 if the effort value is out of range
int Gripper::setEffort(int effort)
{

    /*
    // Check if the gripper is homed
    if (!isHomed())
    {
        return -1; // Gripper not homed
    }

    */

    // Validate the effort value
    if (effort < -100 || effort > 100)
    {
        return -2; // Effort value out of range
    }

    //Serial.println("Setting effort to " + String(effort));

    // Map effort to servo pulse width
    int targetMicroseconds = map(effort, -100, 100, 700, 2300);

    // Set the servo position
    // this->servo.writeMicroseconds(targetMicroseconds);

    // Return the current position of the servo
    // return this->servo.readMicroseconds();

    servo.writeMicroseconds(targetMicroseconds);

    // Return the current position of the servo
    return targetMicroseconds; //servo.readMicroseconds();
}

void Gripper::openTime(){
    setEffort(-30);
    delay(12800);
    setEffort(0);
}

void Gripper::closeTime(){
    setEffort(30);
    delay(13000);
    setEffort(0);
}

// returns the grippers current position from the potentiometer on a scale of 0-100 where 0 is fully open and 100 is fully closed
int Gripper::readPosition()
{
    // Check if the gripper is homed
    if (!homed)
    {
        return -1;
    }

    // Read the grippers current position from the potentiometer's resistance
    int potValue = analogRead(potPin);

    return map(potValue, minPot, maxPot, 0, 100);
}

void Gripper::goToPosition(int position)
{
    const float Kp = 1;
    const float tolerance = 8;

    // minimum ammount of movement to prevent the gripper from stalling
    const float minChangeThreshold = 2;

    // Check if the gripper is homed
    if (!isHomed())
    {
        return;
    }

    const int startPosition = readPosition();
    int lastPos = startPosition;
    int missedCounter = 0;

    const int missedThreshold = 5;

    while (true)
    {
        int pos = readPosition();

        if (abs(pos - lastPos) < minChangeThreshold)
        {
            missedCounter++;
            if (missedCounter > missedThreshold)
            {
//                Serial.println("Missed threshold, retunring to " + String(startPosition) + "\n");
                break;
                //goToPosition(startPosition); // return to starting position
            }
        }
        else
        {
            missedCounter = 0;
        }

        float error = position - pos;
        int effort = Kp * error;

        int newEffort = map(abs(effort), 0, 100, 20, 100);

        if (effort > 0)
        {
            newEffort = -1 * newEffort;
        }

//        Serial.println("Error: " + String(error) + " Effort: " + String(effort) + " Position: " + String(readPosition()) + " Target: " + String(position) + "\n");
        setEffort(newEffort);
        if (abs(error) < tolerance)
        {
            setEffort(0);
            break;
        }
    }
}

// Returns true if the gripper is homed
bool Gripper::isHomed()
{
    return homed;
}

// Homes the gripper to the closed position
void Gripper::home()
{
    homed = true;

    minPot = -1;
    maxPot = -1;

    const int timeStepMS = 100;    // time between each reading in ms, lower readings are more accurate but bog down the processor so its a give and take situation
    const int analogThreshold = 2; // the threshold for the potentiometer to stop moving

    int stallCounter = 0;
    const int stallThreshold = 5;

    int prevPosition = analogRead(potPin);
    int prevTime = millis();

    // set the effort to 100 to close the gripper
    setEffort(100);
    delay(100);
    while (true)
    {
        // Only run every timeStepMS
        if (millis() - prevTime > timeStepMS)
        {
            int currentPosition = analogRead(potPin);
            Serial.println("Position difference " + String(abs(currentPosition - prevPosition)) + ", Threashold " + String(analogThreshold) + " Position: " + String(currentPosition) + " stallCounter: " + String(stallCounter) + "\n");
            // partial stall detection
            if (currentPosition != 0 && prevPosition != 0) // deal with the fact that the potentiometer can read 0 when close to the open extereme
            {
                if (abs(currentPosition - prevPosition) < analogThreshold)
                {
                    stallCounter++;
                    if (stallCounter > stallThreshold)
                    {
                        Serial.println("Stalled");
                        minPot = currentPosition;
                        break;
                    }
                }
                else
                {
                    stallCounter = 0;
                }
            }

            prevPosition = currentPosition;
            prevTime = millis();
        }
    }

    stallCounter = 0;
    setEffort(0);
    homed = true;

    Serial.println("Homed");
    Serial.println("Min pot: " + String(minPot) + "\n");
}

// return the servo pin (for debugging purposes)
int Gripper::getServoPin()
{
    return servoPin;
}

// return if attached to servo (for debugging purposes)
bool Gripper::isAttached()
{
    return true;//servo.attached();
}

// return the last sent microseconds (for debugging purposes)
int Gripper::getMicroseconds()
{
    return 30;//servo.readMicroseconds();
}

// print debugging info
void Gripper::debug()
{
    Serial.println("Servo pin " + String(servoPin));
//    Serial.println("Is attacked: " + String(servo.attached()));
//    Serial.println("Last us sent: " + String(servo.readMicroseconds()));
    Serial.println("Calculated Position: " + String(readPosition()));
    Serial.println("Analog Position: " + String(analogRead(potPin)));
    Serial.println();
}
