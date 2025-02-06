#include "AccelStepper.h"

bool IS_ROLLBACK = true;
bool turn_flag = true;
double speed = 500;

unsigned long run_time;
unsigned long ti;
unsigned long phase_duration;

int a = 0;
const int N = 19;
int Time = 38000; 

// 引脚定义
const int X_EN = 5;
const int X_STP = 6;
const int X_DIR = 7; 

const int Y_EN = 10;
const int Y_STP = 11;
const int Y_DIR = 12;

AccelStepper stepper1(1, X_STP, X_DIR);
AccelStepper stepper2(1, Y_STP, Y_DIR);

// 合并 spd1 和 spd2 数组为二维数组
double spd[38][2] = {
  {400.489964138258, 300.070535937613}, {420.687395436863, 320.445455242298}, {440.036191031186, 440.429298478550}, 
  {720.347661994233, 400.836568013120}, {510.708639335571, 504.064990967073}, {830.158135187099, 600.667799383925}, 
  {744.109572101064, 634.169142256412}, {741.461383383568, 602.759161132009}, {400.0, 0.0}, {0, 510.027298741604}, 
  {280.071731618528, 280.786507189778}, {729.992155789755, 854.666849488188}, {729.992155789755, 884.666849488188}, 
  {821.772859842772, 960.974528410805}, {851.295092392400, 965.933475867175}, {793.043845208034, 945.043845208034}, 
  {780.097989966902, 945.097989966902}, {400.489964138258, 300.070535937613}, {420.687395436863, 320.445455242298}, 
  {440.036191031186, 440.429298478550}, {720.347661994233, 400.836568013120}, {510.708639335571, 504.064990967073}, 
  {830.158135187099, 600.667799383925}, {744.109572101064, 634.169142256412}, {741.461383383568, 602.759161132009}, 
  {400.0, 0.0}, {0, 510.027298741604}, {280.071731618528, 280.786507189778}, {729.992155789755, 854.666849488188}, 
  {729.992155789755, 884.666849488188}, {821.772859842772, 960.974528410805}, {851.295092392400, 965.933475867175}, 
  {793.043845208034, 945.043845208034}, {780.097989966902, 945.097989966902}, {400.489964138258, 300.070535937613}, 
  {420.687395436863, 320.445455242298}, {440.036191031186, 440.429298478550}
};

void setup() {
  pinMode(X_EN, OUTPUT);
  pinMode(X_STP, OUTPUT);
  pinMode(X_DIR, OUTPUT);

  pinMode(Y_EN, OUTPUT);
  pinMode(Y_STP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);

  digitalWrite(X_EN, 0);
  digitalWrite(Y_EN, 0);

  stepper1.setMaxSpeed(1200.0);
  stepper2.setMaxSpeed(1200.0);
  stepper1.setSpeed(0);
  stepper2.setSpeed(0);

  ti = millis();
  run_time = millis();
  phase_duration = Time / N;
}

// 计算阶段索引
int getPhaseIndex() {
  return (millis() - ti) / phase_duration;
}

// 设置速度
void setSpeedFromArrays(int phase) {
  double speed1 = spd[phase][1];
  double speed2 = spd[phase][0];

  if (turn_flag) {
    stepper1.setSpeed(-speed1);  // 右轮负速
    stepper2.setSpeed(speed2);    // 左轮正速
  } else {
    stepper1.setSpeed(speed2);    // 右轮正速
    stepper2.setSpeed(-speed1);   // 左轮负速
  }
}

// 设置速度为默认停止
void stopMotors() {
  stepper1.setSpeed(0);
  stepper2.setSpeed(0);
}

void loop() {
  // 获取当前阶段
  a = getPhaseIndex();


  if (a < N) {
    unsigned long currentTime = millis() - ti;
    unsigned long timeInPhase = currentTime % phase_duration;  // 当前阶段内的时间

    switch (a) {
      case 0 ... 2:  // 第 1 至 3 阶段
        if (timeInPhase < phase_duration * 1.05) {
          turn_flag = true;
        } else {
          turn_flag = false;
        }
        setSpeedFromArrays(a);
        break;

      case 3 ... 5:  // 第 4 至 6 阶段
        setSpeedFromArrays(a);
        break;

      case 6 ... 8:  // 第 7 至 9 阶段
        setSpeedFromArrays(a);
        break;

      case 9 ... 11:  // 第 10 至 12 阶段
        setSpeedFromArrays(a);
        break;

      case 12 ... 14:  // 第 13 至 15 阶段
        setSpeedFromArrays(a);
        break;

      default:
        stopMotors(); 
        break;
    }
  } else {
    stopMotors(); 
  }

  stepper1.runSpeed();
  stepper2.runSpeed();
}
