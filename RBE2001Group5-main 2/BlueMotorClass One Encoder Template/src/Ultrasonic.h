#pragma once
#include <Arduino.h>

class UltrasonicRangeFinder
{
public:
    UltrasonicRangeFinder();
    void init(int pollFreq);
    double getDist(); //measured distance in cm
    void update();
    void ping(); //Give me a ping, Vasili. One ping only, please.


private:
    static void echo();
    unsigned int updateTime;
    long updateTimer = millis();
//    static long echoTimer;
    static const int TRIG = 12;
    static const int ECHO = 13;
//    static long distance;
};