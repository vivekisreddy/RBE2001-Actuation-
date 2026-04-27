#include "DiffDriveOdo.h"
#include "Gyro.h"
#include <Romi32U4Motors.h>
#include <Romi32U4.h>


class Drivetrain
{
public:
    Drivetrain();
    void update(); //should be the highest rate thing called, updates angle AB filter and odo
    bool moveToPoint(double targetX, double targetY); //non-blocking
    void init(); //blocks for up to 2 seconds to calibrate IMU
    DiffDriveLocalizer odometry = DiffDriveLocalizer(0.0150723051799, 13.8556);
    Gyro gyro;
    double angleEstimate = 0;
    double rateEstimate = 0;
    double lSpeed = 0;
    double rSpeed = 0;
    double dist = 0;
    double bearing = 0;
private:
    long loopTime = micros();
    double aO = 0.2; //alpha-beta filter values for combining odometry and imu rate data for angle estimation
    double aG = 0.08;
    double bO = 0.08;
    double bG = 0.9;
};