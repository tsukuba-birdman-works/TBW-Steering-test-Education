/*
  07_Ics_IdWriter.ino
  近藤科学サーボ (ICS 3.5 / 3.6) ID読み取り・書き込みツール (ESP32版)

  [概要]
  近藤科学の専用ソフト「ICS Manager」や専用USBアダプターを使わずに、
  ESP32 と Steering_27 / Servo_27 基板だけでサーボのID確認および変更を行うツールです。

  [超重要事項]
  IDを書き込む際は、必ず【変更したいサーボを1台だけ】接続してください。
  複数台接続した状態で書き込むと、繋がっている全サーボが同じIDに書き換わってしまいます！

  [ピン配置]
  - ICS TX  : GPIO 25 (MAX3490 DI へ)
  - ICS RX  : GPIO 26 (MAX3490 RO へ)
  - ICS DIR : 使わない (MAX3490 に送受信切替ピンは無い)
  
  [通信設定]
  - PCシリアルモニタ : 115200 bps
  - ICS通信ボーレート : 115200 bps (SERIAL_8E1)
*/

#include <Arduino.h>

#define ICS_SERIAL    Serial2
#define ICS_TX_PIN    25
#define ICS_RX_PIN    26
#define ICS_DIR_PIN   -1 // -1=使わない。DE,/RE端子のあるモジュールで試すときだけピン番号にする
#define ICS_BAUDRATE  115200

#define TIMEOUT_US    5000

static inline void ics_dir_tx() {
#if ICS_DIR_PIN >= 0
  digitalWrite(ICS_DIR_PIN, HIGH);
  delayMicroseconds(5);
#endif
}

static inline void ics_dir_rx() {
#if ICS_DIR_PIN >= 0
  digitalWrite(ICS_DIR_PIN, LOW);
#endif
}

static void ics_clear_rx() {
  while (ICS_SERIAL.available() > 0) {
    ICS_SERIAL.read();
  }
}

// 接続サーボのIDを読み取る (1台のみ接続されている前提)
int readServoId() {
  uint8_t tx[4] = {0xFF, 0x00, 0x00, 0x00};

  ics_clear_rx();
  ics_dir_tx();
  ICS_SERIAL.write(tx, 4);
  ICS_SERIAL.flush();
  ics_dir_rx();

  uint8_t rx[5];
  int n = 0;
  bool echo_skipped = false;
  unsigned long start_us = micros();

  while (micros() - start_us < TIMEOUT_US) {
    if (ICS_SERIAL.available() <= 0) continue;
    rx[n++] = (uint8_t)ICS_SERIAL.read();

    // 4バイトのエコーバックをスキップ
    if (!echo_skipped && n >= 4) {
      if (rx[0] == tx[0] && rx[1] == tx[1] && rx[2] == tx[2] && rx[3] == tx[3]) {
        echo_skipped = true;
        n = 0;
        continue;
      }
    }

    if (echo_skipped && n >= 1) {
      // 返信は 0xE0 | ID
      return rx[0] & 0x1F;
    }
  }
  return -1; // タイムアウト
}

// サーボに新しいIDを書き込む (1台のみ接続されている前提)
bool writeServoId(uint8_t new_id) {
  if (new_id > 31) return false;

  uint8_t tx[4];
  tx[0] = 0xE0 | (new_id & 0x1F);
  tx[1] = 0x01;
  tx[2] = 0x01;
  tx[3] = 0x01;

  ics_clear_rx();
  ics_dir_tx();
  ICS_SERIAL.write(tx, 4);
  ICS_SERIAL.flush();
  ics_dir_rx();

  uint8_t rx[5];
  int n = 0;
  bool echo_skipped = false;
  unsigned long start_us = micros();

  while (micros() - start_us < TIMEOUT_US) {
    if (ICS_SERIAL.available() <= 0) continue;
    rx[n++] = (uint8_t)ICS_SERIAL.read();

    if (!echo_skipped && n >= 4) {
      if (rx[0] == tx[0] && rx[1] == tx[1] && rx[2] == tx[2] && rx[3] == tx[3]) {
        echo_skipped = true;
        n = 0;
        continue;
      }
    }

    if (echo_skipped && n >= 1) {
      uint8_t ack_id = rx[0] & 0x1F;
      return (ack_id == new_id);
    }
  }
  return false;
}

void printMenu() {
  Serial.println("\n------------------------------------------------");
  Serial.println("  近藤科学サーボ ID管理メニュー (ESP32)");
  Serial.println("------------------------------------------------");
  Serial.println(" [r] : 現在接続されているサーボのIDを読み取る");
  Serial.println(" [w] : 新しいIDを書き込む (例: w1 -> ID 1を設定)");
  Serial.println(" [1] : ラダー推奨ID (ID 1) を一発書き込み");
  Serial.println(" [6] : エレベーター推奨ID (ID 6) を一発書き込み");
  Serial.println(" ※ID書き込み時は【必ず対象サーボ1台だけ】を接続してください！");
  Serial.print("\nコマンド入力 > ");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

#if ICS_DIR_PIN >= 0
  digitalWrite(ICS_DIR_PIN, LOW);
  pinMode(ICS_DIR_PIN, OUTPUT);
  digitalWrite(ICS_DIR_PIN, LOW);
#endif

  ICS_SERIAL.begin(ICS_BAUDRATE, SERIAL_8E1, ICS_RX_PIN, ICS_TX_PIN);
  delay(50);

  Serial.println("\n=============================================");
  Serial.println("  07. Kondo ICS Servo ID Writer (No-Manager) ");
  Serial.println("=============================================");
  printMenu();
}

void handleCommand(const char* cmd) {
  if (cmd[0] == '\0') return;

  char c = cmd[0];

  if (c == 'r' || c == 'R') {
    Serial.println("\nサーボIDを読み取り中...");
    int id = readServoId();
    if (id >= 0) {
      Serial.print(">>> 接続サーボのID: [ ");
      Serial.print(id);
      Serial.println(" ] です。");
    } else {
      Serial.println(">>> [エラー] サーボから返答がありません。配線・電源(6V~11V)・RS485を確認してください。");
    }
    printMenu();
  }
  else if (c == '1') {
    Serial.println("\nサーボに [ID 1 (ラダー用)] を書き込みます...");
    if (writeServoId(1)) {
      Serial.println(">>> [成功!] ID 1 の書き込みが完了しました。");
    } else {
      Serial.println(">>> [失敗] 書き込みに失敗しました。1台だけ接続されているか確認してください。");
    }
    printMenu();
  }
  else if (c == '6') {
    Serial.println("\nサーボに [ID 6 (エレベーター用)] を書き込みます...");
    if (writeServoId(6)) {
      Serial.println(">>> [成功!] ID 6 の書き込みが完了しました。");
    } else {
      Serial.println(">>> [失敗] 書き込みに失敗しました。1台だけ接続されているか確認してください。");
    }
    printMenu();
  }
  else if (c == 'w' || c == 'W') {
    int target = 0;
    bool has_digit = false;
    for (int i = 1; cmd[i] != '\0'; i++) {
      if (cmd[i] >= '0' && cmd[i] <= '9') {
        target = target * 10 + (cmd[i] - '0');
        has_digit = true;
      }
    }
    if (!has_digit || target > 31) {
      Serial.println(">>> [エラー] IDは 0 ~ 31 の範囲で指定してください (例: w1, w6)");
    } else {
      Serial.print("\nサーボに [ID ");
      Serial.print(target);
      Serial.println("] を書き込みます...");
      if (writeServoId((uint8_t)target)) {
        Serial.print(">>> [成功!] ID ");
        Serial.print(target);
        Serial.println(" の書き込みが完了しました。");
      } else {
        Serial.println(">>> [失敗] 書き込みに失敗しました。");
      }
    }
    printMenu();
  }
}

void loop() {
  static char buf[32];
  static int idx = 0;

  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      buf[idx] = '\0';
      handleCommand(buf);
      idx = 0;
      continue;
    }
    if (idx < (int)sizeof(buf) - 1) {
      buf[idx++] = c;
    }
  }
}
