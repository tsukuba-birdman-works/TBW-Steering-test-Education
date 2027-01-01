/*
  00_ESP32_Check.ino
  ESP32 単体接続・書き込み・シリアル通信チェックプログラム

  [目的]
  - 外付け部品・配線なしで、USBケーブル1本でPCとESP32をつなぐだけでテストできます。
  - VS Code や Arduino IDE から「書き込みができるか」「シリアルモニタが読めるか」を最初に確認するためのプログラムです。
  - 追加ライブラリは一切不要です。

  [確認できること]
  1. 基板上のLED点滅 (多くのESP32ボードで GPIO 2 のLEDが1秒ごとに点滅します)
  2. シリアルモニタ表示 (115200 bps で起動情報と1秒ごとのカウントを表示)
  3. 基板上の「BOOT」ボタン反応 (ボタンを押すとメッセージが出ます)
  4. シリアル送信テスト (PCから文字を送るとそのままオウム返しします)
*/

#include <Arduino.h>

// 多くのESP32開発ボードでオンボードLEDがつながっているピン (無いボードでも動作に支障なし)
#ifdef LED_BUILTIN
  #define ONBOARD_LED_PIN LED_BUILTIN
#else
  #define ONBOARD_LED_PIN 2
#endif

// ESP32開発ボード上の「BOOT」(または IO0) ボタンのピン
#define BOOT_BTN_PIN 0

unsigned long last_tick_ms = 0;
unsigned long counter = 0;
bool led_state = false;
bool last_btn_pressed = false;

void printChipInfo() {
  Serial.println("\n==========================================");
  Serial.println("  00. ESP32 Connection & Upload Check OK!");
  Serial.println("==========================================");
  Serial.print("  Chip Model    : "); Serial.println(ESP.getChipModel());
  Serial.print("  Chip Revision : "); Serial.println(ESP.getChipRevision());
  Serial.print("  CPU Cores     : "); Serial.println(ESP.getChipCores());
  Serial.print("  CPU Freq      : "); Serial.print(ESP.getCpuFreqMHz()); Serial.println(" MHz");
  Serial.print("  Flash Size    : "); Serial.print(ESP.getFlashChipSize() / (1024 * 1024)); Serial.println(" MB");
  Serial.print("  Free Heap     : "); Serial.print(ESP.getFreeHeap() / 1024); Serial.println(" KB");
  Serial.println("------------------------------------------");
  Serial.println(" [テスト方法]");
  Serial.println("  1. 1秒ごとにカウントが増えれば受信OK!");
  Serial.println("  2. 基板上の [BOOT] ボタンを押してみてください");
  Serial.println("  3. シリアルモニタから好きな文字を送ると返信します");
  Serial.println("==========================================\n");
}

void setup() {
  Serial.begin(115200);
  pinMode(ONBOARD_LED_PIN, OUTPUT);
  pinMode(BOOT_BTN_PIN, INPUT_PULLUP);

  // シリアルモニタを開く猶予として少し待つ
  delay(1500);
  printChipInfo();
}

void loop() {
  unsigned long now = millis();

  // 1. 基板上の BOOT ボタン (GPIO 0) の押下チェック
  bool btn_pressed = (digitalRead(BOOT_BTN_PIN) == LOW);
  if (btn_pressed != last_btn_pressed) {
    delay(20); // 簡易チャタリング対策
    btn_pressed = (digitalRead(BOOT_BTN_PIN) == LOW);
    if (btn_pressed != last_btn_pressed) {
      last_btn_pressed = btn_pressed;
      if (btn_pressed) {
        Serial.println(">>> [BUTTON] 基板上の BOOT ボタンが押されました! <<<");
        digitalWrite(ONBOARD_LED_PIN, HIGH);
      } else {
        Serial.println(">>> [BUTTON] BOOT ボタンが離されました。");
        digitalWrite(ONBOARD_LED_PIN, LOW);
      }
    }
  }

  // 2. PCからのシリアル受信(オウム返し)テスト
  if (Serial.available() > 0) {
    char buf[64];
    int idx = 0;
    unsigned long rx_start = millis();
    while (millis() - rx_start < 30) {
      while (Serial.available() > 0) {
        char c = (char)Serial.read();
        if (c == '\r' || c == '\n') continue;
        if (idx < (int)sizeof(buf) - 1) {
          buf[idx++] = c;
        }
        rx_start = millis();
      }
    }
    buf[idx] = '\0';
    if (idx > 0) {
      if (buf[0] == 'i' && buf[1] == '\0') {
        printChipInfo();
      } else {
        Serial.print(">>> [ECHO] ESP32が受信しました: \"");
        Serial.print(buf);
        Serial.println("\" (双方向通信OK!)");
      }
    }
  }

  // 3. 1秒ごとの生存確認カウント & LED点滅
  if (now - last_tick_ms >= 1000) {
    last_tick_ms = now;
    counter++;
    led_state = !led_state;
    if (!last_btn_pressed) {
      digitalWrite(ONBOARD_LED_PIN, led_state ? HIGH : LOW);
    }

    Serial.print("[OK] 稼働中: ");
    Serial.print(counter);
    Serial.print(" 秒経過 | LED(GPIO");
    Serial.print(ONBOARD_LED_PIN);
    Serial.print("): ");
    Serial.println(led_state ? "ON" : "OFF");
  }
}

