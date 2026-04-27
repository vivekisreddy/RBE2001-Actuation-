#pragma once

struct Position {
    double x; //x-y coordinates in centimeters
    double y;
    double odoYaw; //odoYaw in radians
    double yaw;
};

class DiffDriveLocalizer
{
public:
    DiffDriveLocalizer(double cmPerTick, double trackWidth);
    void updatePosition(int leftEncoder, int rightEncoder, double filteredYaw);
    Position getPosition();
    void setVals(double cmPerTick, double trackWidth);
private:
    double cmPerTick;
    double trackWidth;
    long prevTime;
    double prevLeftDist;
    double prevRightDist;
    double prevYawAngle;
    double x;
    double y;
    double odoYaw;
    double yaw;
};

