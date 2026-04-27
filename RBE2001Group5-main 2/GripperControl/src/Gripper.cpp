#include "gripper.h"
#include <Arduino.h>
#include "fifo.h"

const float Kp = 1;
const float Ki = 0.1;  // Tuning needed
const float Kd = 0.01; // Tuning needed

Servo servo;
FIFO fifo(20); // FIFO buffer for storing the last 10 position readings

Gripper::Gripper(const int potPin, const int servoPin) : minPot(-1), maxPot(0), potRange(1023), potPin(potPin), servoPin(servoPin), homed(false), initialized(false)
{
}

// initialize the gripper in setup
void Gripper::init()
{
    // FS90R servo has a range of 700-2300micro seconds: https://www.pololu.com/file/0J1867/FS90R.pdf
    servo.attach(servoPin, 700, 2300);

    // Set servo to middle effort for no movement
    setEffort(0);

    // set the potentiometer's pin to analog input
    pinMode(potPin, INPUT);

    initialized = true;
}

// Set the effort/speed of the gripper servo on a scale of -100 to 100 where -100 is full speed open and 100 is full speed closed
// Returns the current power of the servo in microseconds after setting the effort
// Returns -1 if the gripper is not homed
// Returns -2 if the effort value is out of range
int Gripper::setEffort(int effort)
{
    // Validate the effort value
    if (effort < -100 || effort > 100)
    {
        return -2; // Effort value out of range
    }

    // Serial.println("Setting effort to " + String(effort));

    // Map effort to servo pulse width
    int targetMicroseconds = map(effort, -100, 100, 700, 2300);

    servo.writeMicroseconds(targetMicroseconds);

    // Return the current position of the servo
    return servo.readMicroseconds();
}

// returns the grippers current position from the potentiometer on a scale of 0-100 where 0 is fully open and 100 is fully closed
int Gripper::readPosition()
{
    // Check if the gripper is homed
    if (!homed)
    {
        return -1;
    }

    // Read the grippers current position from the potentiometer's resistance
    int potValue = analogRead(potPin);

    return map(potValue, minPot, maxPot, 0, 100);
}

void Gripper::goToPosition(int position)
{
    const float tolerance = 0.5;
    float integral = 0;
    int previous_error = 0;

    // Check if the gripper is homed
    if (!isHomed())
    {
        return;
    }

    while (true)
    {
        float pos = readPosition();
        float error = position - pos;

        integral += error;
        float derivative = error - previous_error;
        previous_error = error;

        float effort = Kp * error + Ki * integral + Kd * derivative;

        effort = constrain(effort, -100, 100);

        float newEffort = map(abs(effort), 0, 100, 20, 100);

        if (effort > 0)
        {
            newEffort = -1 * newEffort;
        }

        // Serial.println("Error: " + String(error) + " Effort: " + String(effort) + " Position: " + String(readPosition()) + " Target: " + String(position) + "\n");
        setEffort(newEffort);

        if (abs(error) < tolerance)
        {
            setEffort(0);
            break;
        }
    }
}

// Returns true if the gripper is homed
bool Gripper::isHomed()
{
    return homed;
}

// Homes the gripper to the closed position
void Gripper::home()
{
    homed = true;

    minPot = -1;
    maxPot = -1;

    const int timeStepMS = 20;     // time between each reading in ms, lower readings are more accurate but bog down the processor so its a give and take situation
    const int analogThreshold = 2; // the threshold for the potentiometer to stop moving

    int stallCounter = 0;
    const int stallThreshold = 10;

    int prevPosition = analogRead(potPin);
    int prevTime = millis();

    // set the effort to 100 to close the gripper
    setEffort(100);
    delay(250); // Compensate for intial backlash
    while (true)
    {
        // Only run every timeStepMS
        if (millis() - prevTime > timeStepMS)
        {
            int currentPosition = analogRead(potPin);
            // Serial.println("Position difference " + String(abs(currentPosition - prevPosition)) + ", Threashold " + String(analogThreshold) + " Position: " + String(currentPosition) + " stallCounter: " + String(stallCounter) + "\n");
            //  partial stall detection

            if (abs(currentPosition - prevPosition) < analogThreshold)
            {
                stallCounter++;
                if (stallCounter > stallThreshold)
                {
                    Serial.println("Stalled");
                    minPot = currentPosition;
                    break;
                }
            }
            else
            {
                stallCounter = 0;
            }

            prevPosition = currentPosition;
            prevTime = millis();
        }
    }

    stallCounter = 0;
    setEffort(0);
    homed = true;

    Serial.println("Homed");
    Serial.println("Min pot: " + String(minPot) + "\n");
}

// print debugging info
void Gripper::debug()
{
    Serial.println("Servo pin " + String(servoPin));
    Serial.println("Is attacked: " + String(servo.attached()));
    Serial.println("Last us sent: " + String(servo.readMicroseconds()));
    Serial.println("Calculated Position: " + String(readPosition()));
    Serial.println("Analog Position: " + String(analogRead(potPin)));
    Serial.println();
}

bool Gripper::closeOnObject()
{
    const int targetPosition = 1; // Adjust as needed
    const float tolerance = 0.5;
    const float stallTolerance = 0.25;
    const int msDelay = 50;
    unsigned long prevTime = millis();

    fifo.clear();

    // Check if the gripper is homed
    if (!isHomed())
    {
        return false;
    }

    // Save the original position of the gripper
    int originalPosition = readPosition();

    // Move towards the target position until within tolerance or timeout occurs
    while (true)
    {
        unsigned long currentTime = millis();
        if (currentTime - prevTime >= msDelay)
        {
            float currentPosition = readPosition();
            fifo.push(currentPosition);
            int direction = (currentPosition > targetPosition) ? 1 : -1; // Determine direction to move
            setEffort(100 * direction);                                  // Move towards target with maximum effort

            float movementAverage = abs(fifo.average() - currentPosition);
            // Serial.println("Position: " + String(currentPosition) + " Average: " + String(fifo.average()) + " Movement: " + String(movementAverage) + "\n");

            // Check if gripper is within tolerance of the target position
            if (abs(currentPosition - targetPosition) < tolerance)
            {
                Serial.println("Grabbed pannel at " + String(currentPosition) + " with average position " + String(fifo.average()) + " And averaged movement of " + String(movementAverage) + "\n");
                setEffort(0); // Stop the gripper
                fifo.print();
                return true; // Object closed successfully
            }

            prevTime = currentTime;

            // Check if gripper is stalled
            if (fifo.isFull() && movementAverage < stallTolerance)
            {

                Serial.println("Stalled at " + String(currentPosition) + " with average " + String(fifo.average()) + "And averaged movement of " + String(movementAverage) + "\n");
                // Gripper is stalled
                // Return the gripper to its original position
                goToPosition(originalPosition);
                fifo.print();
                return false; // Failed to close on object
            }

            if(fifo.isFull()){
                fifo.print();
            }
        }
    }

    // This line will never be reached, but it's here for code completeness
    return false;
}
