#include "Ultrasonic.h"
double distance = 0;
long echoTimer = 0;
bool waitingForEcho = false;

UltrasonicRangeFinder::UltrasonicRangeFinder() {
}

void UltrasonicRangeFinder::init(int pollFreq) {
    this->updateTime = pollFreq;
    attachInterrupt(digitalPinToInterrupt(ECHO), echo, CHANGE);
    echoTimer = micros();
    distance = 0;
    pinMode(TRIG, OUTPUT);
    pinMode(ECHO, INPUT);

}

double UltrasonicRangeFinder::getDist() {
    return distance;
}

void UltrasonicRangeFinder::update() {
    if(((millis() - updateTimer) >= updateTime) && !waitingForEcho){
        updateTimer = millis();
        ping();
    }
}

void UltrasonicRangeFinder::ping() {
    noInterrupts();
//    digitalWrite(TRIG, LOW);
//    delayMicroseconds(2);
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(7);
    digitalWrite(TRIG, LOW);
    waitingForEcho = true;
    interrupts();
}

void UltrasonicRangeFinder::echo() {
    if(digitalRead(ECHO) == HIGH){
        echoTimer = micros();
    }else{
        waitingForEcho = false;
        double echoTime = micros() - echoTimer;
        distance = echoTime * 0.00034 / 2.0; // * 0.00034 / 2.0

    }
}