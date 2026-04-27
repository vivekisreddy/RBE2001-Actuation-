#include <Arduino.h>
#include <wpi-32u4-lib.h>
#include <irdecoder.h>
#include <ir_codes.h>

// FSM states
#define IDLE 0
#define FORWARD 1
#define TURN_LEFT 2
#define TURN_RIGHT 3

// pin definitions
#define IR_Pin 14  // IR receiver pin
#define LED_PIN 13 // on board LED

// IR codes
#define FORWARD_CODE UP_ARROW
#define LEFT_CODE LEFT_ARROW
#define RIGHT_CODE RIGHT_ARROW
#define STOP_CODE PLAY_PAUSE

Chassis chassis;
IRDecoder irDecoder(IR_Pin);

int state = IDLE;
long startTime = millis();

void setup()
{
  chassis.init();
  pinMode(LED_PIN, OUTPUT);

  // setup the IR decoder
  irDecoder.init();
}

void idle()
{
  chassis.idle();
  irDecoder.init();
}

// Move forward with the setMotorEfforts (int leftEffort, int rightEffort) command. Both wheels should spin at the same rate.
void forward()
{
  // Pid the two wheels together to spin at the same rate
  chassis.setMotorEfforts(100, 100);
}

// When the button LEFT is pressed the robot should spin in place, to the left, for 2000 ms in a NON-BLOCKING CODE
void turnLeft()
{
  chassis.setMotorEfforts(-100, 100);
}

// When the button RIGHT is pressed it should do the same thing, but to the right
void turnRight()
{
  chassis.setMotorEfforts(100, -100);
}

// Every ONE SECOND the LED lights should change state between ON and OFF.
bool blink(bool LEDstate)
{
  if (LEDstate)
  {
    digitalWrite(LED_PIN, HIGH);
    return false;
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
    return true;
  }
}

void loop()
{
  // Check for a key press on the remote
  int16_t keyPress = decoder.getKeyCode();
  if (keyPress >= 0)
  {
    handleIR(keyPress);
  }

  // FSM
  switch (state)
  {
  case IDLE:
    idle();
    break;
  case FORWARD:
    forward();
    break;
  case TURN_LEFT:
    if (millis() - startTime >= 2000)
    {
      state = FORWARD;
    }
    else
    {
      turnLeft();
    }
    break;
  case TURN_RIGHT:
    if (millis() - startTime >= 2000)
    {
      state = FORWARD;
    }
    else
    {
      turnRight();
    }
    break;
  default:
    Serial.println("Unknown State");
    break;
  }
}

void handleIR(int16_t code)
{
  switch (code)
  {
  case STOP_CODE:
    state = IDLE;
    break;
  case FORWARD_CODE:
    state = FORWARD;
    break;
  case LEFT_CODE:
    state = TURN_LEFT;
    startTime = millis();
    break;
  case RIGHT_CODE:
    state = TURN_RIGHT;
    startTime = millis();
    break;
  default:
    Serial.println("Unknown ir code");
    break;
  }
}