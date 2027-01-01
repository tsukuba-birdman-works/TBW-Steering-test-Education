/*
  05_RTC_DS3231_Test.ino
  RTCモジュール (DS3231) 単体テストプログラム
  
  [目的]
  - I2C接続のリアルタイムクロック (DS3231) の動作確認。
  - バックアップ電池の状態 (lostPower) の確認と時刻の読み取り。
  
  [ピン配置]
  - SDA  : GPIO 21
  - SCL  : GPIO 22
  - VCC  : 3.3V または 5V
  - GND  : GND
  
  [必要ライブラリ]
  - RTClib (Adafruit)
  
  [シリアルモニタ]
  - 115200 bps
  - 'a' を送信すると、PCのコンパイル時刻でRTCを補正(時刻合わせ)します。
*/

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

void printDateTime(const DateTime& dt) {
  char buf[30];
  snprintf(buf, sizeof(buf), "%04d/%02d/%02d %02d:%02d:%02d",
           dt.year(), dt.month(), dt.day(),
           dt.hour(), dt.minute(), dt.second());
  Serial.print(buf);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n==================================");
  Serial.println("  05. RTC (DS3231) Read Test");
  Serial.println("==================================");

  Wire.begin();

  if (!rtc.begin()) {
    Serial.println("[ERROR] RTC (DS3231) が見つかりません。");
    Serial.println("配線 (SDA: GPIO21, SCL: GPIO22, 電源, GND) を確認してください。");
    return;
  }

  Serial.println("[OK] RTCモジュールの検出に成功しました。");

  if (rtc.lostPower()) {
    Serial.println("[WARN] RTCの電源が切れていました(バックアップ電池切れまたは初回起動)。");
    Serial.println("コンパイル時刻で時刻を初期化します。");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  Serial.println("ヒント: 'a' キーをシリアルモニタから送信すると、現在のコンパイル時刻で再設定できます。\n");
}

void loop() {
  // 時刻合わせコマンドの受付
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'a' || c == 'A') {
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      Serial.println("\n>>> コンパイル時刻でRTCを補正しました。 <<<");
    }
  }

  DateTime now = rtc.now();
  Serial.print("現在時刻: ");
  printDateTime(now);
  Serial.print(" | 温度: ");
  Serial.print(rtc.getTemperature());
  Serial.println(" C");

  delay(1000);
}

