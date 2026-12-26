// 临时校准代码：仅用于采集1次黑白线数据，记录后即可删除
#define GrayRight1 A2    // 右灰度1
#define GrayRight2 0     // 右灰度2（D0）

void setup() {
  Serial.begin(9600);
  pinMode(GrayRight1, INPUT);
  pinMode(GrayRight2, INPUT);
  
  // 1. 采集黑线数据（50组）
  Serial.println("=== 开始采集黑线数据（50组）===");
  Serial.println("请将右传感器放在黑线上，等待1秒...");
  delay(1000); // 预留时间放好小车
  int rightBlackMin = 1023, rightBlackMax = 0;
  for (int i=0; i<50; i++) {
    int val = (analogRead(GrayRight1) + analogRead(GrayRight2)) / 2;
    rightBlackMin = min(rightBlackMin, val);
    rightBlackMax = max(rightBlackMax, val);
    Serial.print("黑线数据[");
    Serial.print(i+1);
    Serial.print("]：");
    Serial.println(val);
    delay(20);
  }
  // 打印黑线关键值（必须记录这两个数！）
  Serial.print("=== 黑线数据记录：最小值=");
  Serial.print(rightBlackMin);
  Serial.print("，最大值=");
  Serial.println(rightBlackMax);

  // 2. 采集白线数据（50组）
  Serial.println("\n=== 开始采集白线数据（50组）===");
  Serial.println("请将右传感器放在白线上，等待1秒...");
  delay(1000); // 预留时间移到白线
  int rightWhiteMin = 1023, rightWhiteMax = 0;
  for (int i=0; i<50; i++) {
    int val = (analogRead(GrayRight1) + analogRead(GrayRight2)) / 2;
    rightWhiteMin = min(rightWhiteMin, val);
    rightWhiteMax = max(rightWhiteMax, val);
    Serial.print("白线数据[");
    Serial.print(i+1);
    Serial.print("]：");
    Serial.println(val);
    delay(20);
  }
  // 打印白线关键值（必须记录这两个数！）
  Serial.print("=== 白线数据记录：最小值=");
  Serial.print(rightWhiteMin);
  Serial.print("，最大值=");
  Serial.println(rightWhiteMax);

  Serial.println("\n=== 数据采集完成！请记录上述4个值（黑min/黑max/白min/白max）===");
}

void loop() {
  // 采集完成后无需循环，仅执行1次
}