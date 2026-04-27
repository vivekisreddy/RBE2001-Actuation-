#pragma once

class BlueMotor
{
public:
    BlueMotor();
    void setEffort(int effort);
    bool moveTo(long position);
    bool moveToAdvanced(long position);
    long getPosition();
    void reset();
    void setup();
    int lastEffort = 0;
    void setRange(double angle1, double ticks1, double angle2, double ticks2);
    void moveToAngle(double angle);
    void update();
    double getRate();
    void setEffortWithoutDB(int effort);

private:
    void setEffort(int effort, bool clockwise);
    static void isrA();
    static void isrB();
    const int tolerance = 5;
    const int PWMOutPin = 11;
    const int AIN2 = 4;
    const int AIN1 = 20;
    static const int ENCA = 0;
    static const int ENCB = 1;
    long prevPos = 0;
    long prevTime = millis();
    double angle1 = 0;
    double ticks1 = 0;
    double angle2 = 1;
    double ticks2 = 1;
    long positionTicks = 0;
    double rate = 0;
};