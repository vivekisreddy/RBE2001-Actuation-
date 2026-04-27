#include "Drivetrain.h"
#include "EmDash.h"


void Drivetrain::update(){
    odometry.setVals(configVar("cmPerTick"), configVar("trackWidth")); //update trackwidth from EmDash for tuning,  call odo update
    odometry.updatePosition(Romi32U4Encoders::getCountsLeft(), Romi32U4Encoders::getCountsRight(), angleEstimate / 57.2958);
    gyro.update();

    double angleMeasurement = odometry.getPosition().odoYaw * 57.2958; //get angle and rate measurements, update deltaTime
    double rateMeasurement = gyro.getMeasuredDPS();
    double deltaTime = double((micros() - loopTime) / 1E6);
    loopTime = micros();

    angleEstimate = angleEstimate + rateEstimate*deltaTime; //alpha-beta filter for angle estimation, see https://www.kalmanfilter.net/alphabeta.html
    angleEstimate = angleEstimate + aO * (angleMeasurement - angleEstimate) + aG * (gyro.getYaw() - angleEstimate);
    rateEstimate = rateEstimate + bG*(rateMeasurement-rateEstimate) + bO*((angleMeasurement-angleEstimate)/deltaTime);
}

bool Drivetrain::moveToPoint(double targetX, double targetY){
    Position robotPos = odometry.getPosition();

    dist = hypot(targetX - robotPos.x, targetY - robotPos.y);
    bearing = atan2(targetY - robotPos.y, targetX - robotPos.x) * 57.2958;
    double moveP = configVar("moveP");
    double turnP = configVar("turnP");

    if((dist > 0.5) && bool(configVar("doMove"))){ //if not close to target point, move
        if(abs(bearing - angleEstimate) > 10){ // if not facing target point, turn towards it with basic proportional controller
            lSpeed = constrain(-turnP*(bearing - angleEstimate), -100, 100);
            rSpeed = constrain(turnP*(bearing - angleEstimate), -100, 100);
        }else{ //if facing, move towards with proportional controller
            lSpeed = moveP*dist;
            rSpeed = moveP*dist;
        }
        Romi32U4Motors::setSpeeds(lSpeed, rSpeed); //set speeds
    }else{
        Romi32U4Motors::setSpeeds(0, 0); //if at point, stop moving
    }
}

void Drivetrain::init(){
    gyro.init();
    Romi32U4Encoders::init();
    gyro.calibrate(1000);
}

Drivetrain::Drivetrain() {}
