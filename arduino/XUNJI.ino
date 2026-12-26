// 循迹小车控制代码（高灵敏度转向版）
// 电机引脚定义
#define LEFT_MOTOR  5    // 左电机控制引脚
#define RIGHT_MOTOR 9    // 右电机控制引脚

// 灰度传感器引脚定义
#define LEFT_SENSOR  A2  // 左侧灰度传感器
#define RIGHT_SENSOR A3  // 右侧灰度传感器

// 传感器阈值（根据实际环境调整，建议通过串口调试确定）
#define THRESHOLD  170 

// 电机速度参数（优化转向灵敏度）
#define BASE_SPEED  130  // 直行基础速度（可适当降低，避免惯性过大）
#define TURN_SLOW   0// 转向时内侧电机速度（比之前更低，减速更明显）
#define TURN_FAST   250 // 转向时外侧电机速度（比基础速度更高，增强转向力）

void setup() {
  pinMode(LEFT_MOTOR, OUTPUT);
  pinMode(RIGHT_MOTOR, OUTPUT);
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
  stopMotor();
}

void loop() {
  int leftValue = analogRead(LEFT_SENSOR);
  int rightValue = analogRead(RIGHT_SENSOR);

  // 循迹逻辑（增强转向幅度）
  if (leftValue < THRESHOLD && rightValue < THRESHOLD) {
    // 直线行驶：双电机均用基础速度
    goStraight();
  } 
  else if (leftValue < THRESHOLD && rightValue >= THRESHOLD) {
    // 左侧压线（需左转）：左电机慢，右电机快
    turnLeft();
  } 
  else if (leftValue >= THRESHOLD && rightValue < THRESHOLD) {
    // 右侧压线（需右转）：右电机慢，左电机快
    turnRight();
  } 
  else {
    // 偏离轨道：停止
    stopMotor();
  }
  
  delay(10);  // 缩短延时，提升响应速度（原20ms→10ms）
}

// 直行
void goStraight() {
  analogWrite(LEFT_MOTOR, BASE_SPEED);
  analogWrite(RIGHT_MOTOR, BASE_SPEED);
}

// 左转（内侧电机大幅减速，外侧电机加速）
void turnLeft() {
  analogWrite(LEFT_MOTOR, TURN_SLOW);   // 左电机减速更多
  analogWrite(RIGHT_MOTOR, TURN_FAST);  // 右电机加速，增强转向力
}

// 右转（内侧电机大幅减速，外侧电机加速）
void turnRight() {
  analogWrite(LEFT_MOTOR, TURN_FAST);   // 左电机加速，增强转向力
  analogWrite(RIGHT_MOTOR, TURN_SLOW);  // 右电机减速更多
}

// 停止
void stopMotor() {
  analogWrite(LEFT_MOTOR, 0);
  analogWrite(RIGHT_MOTOR, 0);
}