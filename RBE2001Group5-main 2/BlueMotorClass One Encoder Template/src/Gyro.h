#pragma once
#include <Wire.h>
#include <LSM6.h>

class Gyro
{
public:
    Gyro();
    enum DPS{
        DPS245 = 0b0000,
        DPS500 = 0b0100,
        DPS1000 = 0b1000,
        DPS2000 = 0b1100
    };

    void init();
    void calibrate(int milliseconds);
    double getYaw(); //odoYaw in radians
    void update(); //should be called as often as at all possible
    void setDPS(DPS dps);
    DPS getDPS();
    double getMeasuredDPS();



private:
    double yaw;
    double calibrationVal;
    LSM6 imu;
    DPS currentDPS;
    double currentDPSNumerical;
    double readingToDegrees(double reading);
    unsigned long updateTimer;
    double measuredDPS;
};