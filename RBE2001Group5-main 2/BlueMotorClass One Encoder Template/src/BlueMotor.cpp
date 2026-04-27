#include <Arduino.h>
#include <BlueMotor.h>
#include <Romi32U4.h>
#include "Utils.h"
#include "EmDash.h"

long oldValue = 0;
long newValue;
long count = 0;
unsigned time = 0;

BlueMotor::BlueMotor()
{
}

void BlueMotor::setup()
{
    pinMode(PWMOutPin, OUTPUT);
    pinMode(AIN2, OUTPUT);
    pinMode(AIN1, OUTPUT);
    pinMode(ENCA, INPUT);
    pinMode(ENCB, INPUT);
    TCCR1A = 0xA8; //0b10101000; //gcl: added OCR1C for adding a third PWM on pin 11
    TCCR1B = 0x11; //0b00010001;
    ICR1 = 400;
    OCR1C = 0;

    attachInterrupt(digitalPinToInterrupt(ENCA), isrA, CHANGE);
    attachInterrupt(digitalPinToInterrupt(ENCB), isrB, CHANGE);

    reset();
}

void BlueMotor::update() {
    long tempCount;
    noInterrupts();
    tempCount = count;
    interrupts();
    positionTicks = tempCount;
    int currentTime = millis();
    rate = double(positionTicks - prevPos) / double(currentTime - prevTime);
    prevPos = positionTicks;
    prevTime = currentTime;

}

long BlueMotor::getPosition()
{
    return positionTicks;
}

double BlueMotor::getRate(){
    return rate;
}

void BlueMotor::reset()
{
    noInterrupts();
    count = 0;
    interrupts();
}


void BlueMotor::isrA()
{
    int A = digitalRead(ENCA);
    int B = digitalRead(ENCB);

    if (A == B){ // checking on A edges, for checking B edges this will be reversed
        count++;
    }else{
        count--;
    }
}

void BlueMotor::isrB()
{
    int A = digitalRead(ENCA);
    int B = digitalRead(ENCB);

    if (A == B){
        count--;
    }else{
        count++;
    }

}

void BlueMotor::setEffort(int effort)
{
    lastEffort = effort;
    if (effort < 0)
    {
        setEffort(-effort, true);
    }
    else
    {
        setEffort(effort, false);
    }
}

void BlueMotor::setEffortWithoutDB(int effort) {
    // Calculate live band
    int liveBand = 400 - configVar("deadband");

    // Map the user-inputted effort proportionally over the live band
    double adjustedEffort;
    if (effort >= 0) {
        adjustedEffort = lerp(effort, 0, 400,
                              configVar("deadband"), configVar("deadband") + liveBand);
    } else {
        adjustedEffort = lerp(effort, 0, -400,
                              -configVar("deadband"), -configVar("deadband") - liveBand);
    }

    // Apply the adjusted effort to the motor
    setEffort(int(adjustedEffort));
}

void BlueMotor::setEffort(int effort, bool clockwise)
{
//    lastEffort = effort;
    if (clockwise)
    {
        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, LOW);
    }
    else
    {
        digitalWrite(AIN1, LOW);
        digitalWrite(AIN2, HIGH);
    }
    OCR1C = constrain(effort, 0, 400);
}

//Move to this encoder position within the specified
//tolerance in the header file using proportional control
//then stop
//void BlueMotor::moveTo(long target, double kP, double kD, double deadZone, double powUp, double powDown, double slope, double maxP, double velSlope)  {
bool BlueMotor::moveTo(long target)  {
    int currentPos = getPosition(); //read once for to not have different positions or block interrupts
    if (abs(target - currentPos) > tolerance){ //check if within tolerance
        setEffortWithoutDB(int(double((target - currentPos)) * 9)); //if out of tolerance, basic proportional, (target-current)*kP
    }else {
        setEffortWithoutDB(0); //if within tolerance, stop motor moving
    }
    return abs(target - currentPos) < tolerance;
}

//don't worry about this it's a surprise tool that will help us later (prop + deadband correction + velocity feedforward)
bool BlueMotor::moveToAdvanced(long target)  {
        double kP = 8;
        double kD = 350;
        double deadZone = 10;
        double powUp = 160;
        double powDown = -160;
        double slope = 1;
//        double maxP = 400;
        double velSlope = 0.018;
//        int currentPos = getPosition(); //read once for less blocking
//        int currentTime = millis();
        double P = int(double((target - getPosition())) * kP);

//        double rate = double(currentPos - prevPos) / double(currentTime - prevTime);
        double D = (double((target - getPosition()))*velSlope - rate) * kD;

        double pow = P + D;
        double adjustedPow;
        if (abs(pow) < deadZone/2){
            adjustedPow = ((powUp - powDown) / deadZone) * (pow - (deadZone / 2)) + powUp;
        }else if (pow > deadZone/2){
            adjustedPow = slope * (pow - deadZone / 2) + powUp;
        }else{
            adjustedPow = slope * (pow + deadZone / 2) + powDown;
        }
//        if (adjustedPow > maxP){
//            adjustedPow = maxP;
//        }else if (adjustedPow < -maxP){
//            adjustedPow = -maxP;
//        }

//            Serial.print(",");
//            Serial.print("Rate:");
//            Serial.print(String(rate));
//
//            Serial.print(",");
//            Serial.print("RateTarget:");
//            Serial.print(String(double((target - currentPos))*velSlope));
//
//            Serial.print(",");
//            Serial.print("Prop:");
//            Serial.print(String(P));
//
//            Serial.print(",");
//            Serial.print("AdjP:");
//            Serial.print(String(adjustedPow));
//
//            Serial.print(",");
//            Serial.print("Deriv:");
//            Serial.print(String(D));
        setEffort(adjustedPow);
        if (abs(target - getPosition()) > tolerance){
            setEffort(int(adjustedPow)); //int(adjustedPow) +
        }else {
            setEffort(0);
        }
        return abs(target - getPosition()) < tolerance;
//        prevPos = currentPos;
//        prevTime = currentTime;
}

void BlueMotor::setRange(double angle1, double ticks1, double angle2, double ticks2) {
    this->angle1 = angle1;
    this->ticks1 = ticks1;
    this->angle2 = angle2;
    this->ticks2 = ticks2;

}

void BlueMotor::moveToAngle(double angle) {
    moveTo(lerp(angle, angle1, ticks1, angle2, ticks2));
}

