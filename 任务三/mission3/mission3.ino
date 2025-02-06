#include "AccelStepper.h"


//引脚定义
const int X_EN = 5;
const int X_STP = 6;
const int X_DIR = 7; 

const int Y_EN = 10;
const int Y_STP = 11;
const int Y_DIR = 12;

AccelStepper stepper1(1, X_STP, X_DIR);
AccelStepper stepper2(1, Y_STP, Y_DIR);

double speed_left;
double speed_right;

int state ;
int last_state;

int cnt;
int run_time;
String stringdata;

void stopMotors() {
  stepper1.setSpeed(0);
  stepper2.setSpeed(0);
}

void setup() {
  pinMode(X_EN, OUTPUT);
  pinMode(X_STP, OUTPUT);
  pinMode(X_DIR, OUTPUT);

  pinMode(Y_EN, OUTPUT);
  pinMode(Y_STP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);

  pinMode(LED_BUILTIN, OUTPUT);

  digitalWrite(X_EN, 0);
  digitalWrite(Y_EN, 0);
  stepper1.setMaxSpeed(1200.0);
  stepper2.setMaxSpeed(1200.0);
  stepper1.setSpeed(0);
  stepper2.setSpeed(0);

  speed_left  = 0;
  speed_right = 0;
  cnt = 0;
  run_time = 0 ;
  stringdata = "0";
  Serial.begin(9600);
  delay(1000);
}

void loop() {
  static unsigned long lastTime = 0;
  unsigned long currentTime = millis();
  if (Serial.available()&&(currentTime - lastTime) > 50) 
  { 
    while(Serial.available()>0)
    {
        char inChar = (char)Serial.read();
        // Serial.print(Serial.read());
        // Serial.print('\n');
        if(inChar == 'l'&& run_time <30000)
        {
          speed_left = -500;
          speed_right = 0;
          run_time = 30000;
          state = 1;
          Serial.print(8);
          break;
        }
        else if(inChar == 'r'&& run_time <30000)
        {
          speed_left = 0;
          speed_right = 500;
          run_time = 30000;
          state = 2 ;
          Serial.print(6);
          break;
        }
        else if (inChar!= '\r' || inChar!= '\n' )
        {
          state = 0;
        }
        else
        {
          digitalWrite(LED_BUILTIN, LOW);
        }
    }
  }
  else
  {
    cnt++;
    if(cnt>20000)
    {
        digitalWrite(LED_BUILTIN, HIGH);
        cnt = 0;
    }
     
  }

  if (last_state != state && (last_state == 1 || last_state == 2))
  {
    run_time = 30000;

    while(run_time > 0)
    {
      run_time --;
      stepper1.setSpeed(-400);
      stepper2.setSpeed(400);
      stepper1.runSpeed();
      stepper2.runSpeed();
    }
    speed_left = 0;
    speed_right = 0;

  } 
  stepper1.setSpeed(speed_left);
  stepper2.setSpeed(speed_right);
  while(run_time > 0)
  {
    run_time --;
    stepper1.runSpeed();
    stepper2.runSpeed();
    speed_left = 0;
    speed_right = 0;
  }
  last_state = state;
}



