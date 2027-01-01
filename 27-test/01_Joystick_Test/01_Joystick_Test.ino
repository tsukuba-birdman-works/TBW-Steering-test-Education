/*
  01_Joystick_Test.ino
  ジョイスティック単体テストプログラム
  
  [目的]
  - ラダー(GPIO34 / A6) と エレベーター(GPIO35 / A7) のアナログ値を読み取り、
    スティックの稼働範囲(Min / Center / Max)やノイズの大きさを確認する。
  
  [ピン配置]
  - ラダー入力     : GPIO 34 (A6)
  - エレベーター入力 : GPIO 35 (A7)
  - 電源           : 3.3V (ESP32のADCは3.3V基準)
  - GND            : GND
  
  [シリアルモニタ]
  - 115200 bps
*/

#define RUDDER_IN_PIN    34 // A6
#define ELEVATOR_IN_PIN  35 // A7

#define SAMPLES 10 // ノイズ除去のためのサンプリング回数

// 最小・最大・中央値の記録用
int r_min = 4095, r_max = 0;
int e_min = 4095, e_max = 0;

int readFiltered(int pin) {
  long sum = 0;
  int min_v = 4095;
  int max_v = 0;
  for (int i = 0; i < SAMPLES; i++) {
    int v = analogRead(pin);
    sum += v;
    if (v < min_v) min_v = v;
    if (v > max_v) max_v = v;
  }
  return (int)((sum - min_v - max_v) / (SAMPLES - 2));
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=================================");
  Serial.println("  01. Joystick Input Test (ESP32)");
  Serial.println("=================================");
  Serial.println("ジョイスティックを上下左右に大きく動かしてください。");
  Serial.println("最小値(Min)・現在値(Val)・最大値(Max)を計測します。\n");
}

void loop() {
  int r_raw = analogRead(RUDDER_IN_PIN);
  int e_raw = analogRead(ELEVATOR_IN_PIN);

  int r_val = readFiltered(RUDDER_IN_PIN);
  int e_val = readFiltered(ELEVATOR_IN_PIN);

  // 記録の更新
  if (r_val < r_min) r_min = r_val;
  if (r_val > r_max) r_max = r_val;
  if (e_val < e_min) e_min = e_val;
  if (e_val > e_max) e_max = e_val;

  // 表示
  Serial.print("[RUDDER] Raw:");
  Serial.print(r_raw);
  Serial.print(" | Filtered:");
  Serial.print(r_val);
  Serial.print(" (Min:");
  Serial.print(r_min);
  Serial.print(" Max:");
  Serial.print(r_max);
  Serial.print(")  ||  [ELEVATOR] Raw:");
  Serial.print(e_raw);
  Serial.print(" | Filtered:");
  Serial.print(e_val);
  Serial.print(" (Min:");
  Serial.print(e_min);
  Serial.print(" Max:");
  Serial.print(e_max);
  Serial.println(")");

  delay(100);
}

