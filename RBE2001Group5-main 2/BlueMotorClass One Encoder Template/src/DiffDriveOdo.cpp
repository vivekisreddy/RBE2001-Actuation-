#include "DiffDriveOdo.h"
#include <Arduino.h>


DiffDriveLocalizer::DiffDriveLocalizer(double cmPerTick, double trackWidth) {
    this->cmPerTick = cmPerTick;
    this->trackWidth = trackWidth;
    prevTime = millis();
    prevLeftDist = 0;
    prevRightDist = 0;
    prevYawAngle = 0;
    x = 0;
    y = 0;
    odoYaw = 0;

}

void DiffDriveLocalizer::updatePosition(int leftEncoder, int rightEncoder, double filteredYaw) {
    double leftDist = double(leftEncoder) * cmPerTick;
    double rightDist = double(rightEncoder) * cmPerTick;
    double dL = leftDist - prevLeftDist;
    double dR = rightDist - prevRightDist;


    odoYaw = (rightDist - leftDist) / trackWidth;
    yaw = filteredYaw;
    double xScale = cos(yaw);
    double yScale = sin(yaw);

    double dist = (dL + dR) / 2.0;
    double dX = dist * xScale;
    double dY = dist * yScale;

    x += dX;
    y += dY;

//    Serial.print(",");
//    Serial.print("Right:");
//    Serial.print(String(rightEncoder));
//
//    Serial.print(",");
//    Serial.print("Left:");
//    Serial.print(String(leftEncoder));

    prevLeftDist = leftDist;
    prevRightDist = rightDist;
}

Position DiffDriveLocalizer::getPosition() {
    Position position;
    position.x = x;
    position.y = y;
    position.odoYaw = odoYaw;
    position.yaw = yaw;
    return position;
}

void DiffDriveLocalizer::setVals(double cmPerTick, double trackWidth) {
    this->cmPerTick = cmPerTick;
    this->trackWidth = trackWidth;
}
