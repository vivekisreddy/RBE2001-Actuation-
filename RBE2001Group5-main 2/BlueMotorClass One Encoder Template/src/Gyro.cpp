#include "Gyro.h"
#include <Arduino.h>

#include <Wire.h>
#include <LSM6.h>
#define fori(iterVar, iterations) for(int iterVar=0; iterVar < iterations; iterVar++)


Gyro::Gyro() {
    yaw = 0;
    calibrationVal = 0;
}

void Gyro::init(){
    Wire.begin();

    if (!imu.init()){
        while (1){
            Serial.println("Failed to detect and initialize IMU!");
        }
    }
    imu.enableDefault();
    currentDPS = DPS245;
    currentDPSNumerical = 245.0;
    updateTimer = micros();
    measuredDPS = 0;
}

void Gyro::calibrate(int milliseconds) {
    double average = 0;
    fori(i, milliseconds){
        imu.read();
        average += double(imu.g.z);
        delay(1);
    }
    calibrationVal = (average/double(milliseconds));
    calibrationVal = readingToDegrees(calibrationVal);
    yaw = 0;
}

void Gyro::update() {
    imu.read();
    measuredDPS = (readingToDegrees(imu.g.z) - calibrationVal) * 1.2;
    yaw += measuredDPS * double(micros() - updateTimer) / 1.0E6;
    updateTimer = micros();
    if(abs(imu.g.z) > 0x6400){ //autorange because my gyro class is cool and better than pololu
        switch(currentDPS){
            case DPS245: setDPS(DPS500); break;
            case DPS500: setDPS(DPS1000); break;
            case DPS1000: setDPS(DPS2000); break;
            case DPS2000:
                break;
        }
    }
    else if(abs(imu.g.z) < 0x3d00){
        switch(currentDPS){
            case DPS500: setDPS(DPS245); break;
            case DPS1000: setDPS(DPS500); break;
            case DPS2000: setDPS(DPS1000); break;
            case DPS245:
                break;
        }
    }
}

double Gyro::getYaw() {
    return yaw; // tuned calibration constant
}

void Gyro::setDPS(Gyro::DPS dps) {
    currentDPS = dps;
    switch(dps){
        case DPS245:
            currentDPSNumerical=245.0;
            break;
        case DPS500:
            currentDPSNumerical=500.0;
            break;
        case DPS1000:
            currentDPSNumerical=1000.0;
            break;
        case DPS2000:
            currentDPSNumerical=2000.0;
            break;
    }
    imu.writeReg(LSM6::CTRL2_G, 0x80 | dps);
}

Gyro::DPS Gyro::getDPS() {
    return currentDPS;
}

double Gyro::readingToDegrees(double reading) {
    return reading * (currentDPSNumerical/double(0x8000));
}

double Gyro::getMeasuredDPS() {
    return measuredDPS;
}
