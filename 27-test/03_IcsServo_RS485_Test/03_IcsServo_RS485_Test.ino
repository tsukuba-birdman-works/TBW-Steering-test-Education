/*
  03_IcsServo_RS485_Test.ino
  近藤科学サーボ (ICS 3.5 / 3.6) + RS485 通信テストプログラム
  
  [目的]
  - ESP32のUART (Serial2: 8E1 115200bps) -> MAX3490(Steering_27基板) -> MAX3490(Servo_27基板) -> サーボ
    の通信経路が正しく疎通しているか確認する。
  - サーボの送受信(位置指令と現在位置のフィードバック返答)をテストする。
  
  [ピン配置]
  - ICS TX  : GPIO 25 (MAX3490 DI へ)
  - ICS RX  : GPIO 26 (MAX3490 RO へ)
  - ICS DIR : 使わない (MAX3490 に送受信切替ピンは無い)
  
  [操作方法]
  - シリアルモニタ(115200bps)からコマンドを送信してテストできます。
    'c' : ニュートラル位置 (7500) へ移動
    'l' : 左/下 (-30度相当: 6500) へ移動
    'r' : 右/上 (+30度相当: 8500) へ移動
    'f' : 脱力 (フリー状態: パルス0送信)
    's' : 自動往復スイングモード (ON/OFF 切り替え)
    '1' : 操作対象を ID 1 (ラダー) に切り替え
    '6' : 操作対象を ID 6 (エレベーター) に切り替え
    '?' : ID 0~31 の接続サーボを自動スキャン
*/

#include <Arduino.h>

#define ICS_SERIAL       Serial2
#define ICS_TX_PIN       25
#define ICS_RX_PIN       26
#define ICS_DIR_PIN      -1 // -1=使わない。DE,/RE端子のあるモジュールで試すときだけピン番号にする
#define ICS_BAUDRATE     115200

#define ICS_POS_MIN      3500
#define ICS_POS_CENTER   7500
#define ICS_POS_MAX      11500

#define TIMEOUT_US       3000

uint8_t target_id = 1;
bool auto_swing = false;
int swing_dir = 1;
int current_test_pos = ICS_POS_CENTER;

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

// ICSコマンド送信 & 返信受信
bool sendIcsPosition(uint8_t id, int pos, int* feedback_pos) {
  if (feedback_pos) *feedback_pos = -1;

  if (pos != 0) {
    pos = constrain(pos, ICS_POS_MIN, ICS_POS_MAX);
  }

  uint8_t tx[3];
  tx[0] = 0x80 | (id & 0x1F);
  tx[1] = (pos >> 7) & 0x7F;
  tx[2] = pos & 0x7F;

  ics_clear_rx();
  ics_dir_tx();
  ICS_SERIAL.write(tx, 3);
  ICS_SERIAL.flush();
  ics_dir_rx();

  // 受信処理
  uint8_t rx[3];
  int n = 0;
  bool echo_skipped = false;
  unsigned long start_us = micros();

  while (micros() - start_us < TIMEOUT_US) {
    if (ICS_SERIAL.available() <= 0) continue;
    rx[n++] = (uint8_t)ICS_SERIAL.read();
    if (n < 3) continue;

    // 自信のエコーバックをスキップ
    if (!echo_skipped && rx[0] == tx[0] && rx[1] == tx[1] && rx[2] == tx[2]) {
      echo_skipped = true;
      n = 0;
      continue;
    }

    // IDとビットの検証
    if (rx[0] == (tx[0] & 0x7F) && !(rx[1] & 0x80) && !(rx[2] & 0x80)) {
      if (feedback_pos) *feedback_pos = (rx[1] << 7) | rx[2];
      return true;
    }
    return false;
  }
  return false;
}

// 接続サーボを0~31でスキャン
void scanServos() {
  Serial.println("\n--- サーボスキャン開始 (ID 0 ~ 31) ---");
  int found = 0;
  for (uint8_t id = 0; id < 32; id++) {
    int fb = -1;
    // 0指定で現在位置取得(フリー指令)
    if (sendIcsPosition(id, 0, &fb)) {
      Serial.print("  [発見!] サーボ ID ");
      Serial.print(id);
      Serial.print(" | 現在位置フィードバック: ");
      Serial.println(fb);
      found++;
    }
    delay(10);
  }
  if (found == 0) {
    Serial.println("  サーボは見つかりませんでした。配線・電源・ボーレートを確認してください。");
  } else {
    Serial.print("合計 ");
    Serial.print(found);
    Serial.println(" 台のサーボを検出しました。");
  }
  Serial.println("------------------------------------\n");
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
  Serial.println("  03. Kondo ICS + RS485 Communication Test");
  Serial.println("=============================================");
  Serial.println("コマンド一覧:");
  Serial.println("  c : センター (7500) に移動");
  Serial.println("  l : 左/下 (6500) に移動");
  Serial.println("  r : 右/上 (8500) に移動");
  Serial.println("  f : 脱力 (フリー/トルクOFF)");
  Serial.println("  s : 自動スイングモード ON/OFF");
  Serial.println("  1 : 対象を ID 1 (ラダー) に設定");
  Serial.println("  6 : 対象を ID 6 (エレベーター) に設定");
  Serial.println("  ? : 全ID (0~31) スキャン実行\n");

  scanServos();
}

void loop() {
  // シリアル入力の処理
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'c' || c == 'C') {
      auto_swing = false;
      current_test_pos = ICS_POS_CENTER;
      int fb = -1;
      bool ok = sendIcsPosition(target_id, current_test_pos, &fb);
      Serial.print("[ID "); Serial.print(target_id);
      Serial.print("] CENTER (7500) -> 返信: ");
      Serial.println(ok ? String(fb) : "TIMEOUT/NG");
    }
    else if (c == 'l' || c == 'L') {
      auto_swing = false;
      current_test_pos = 6500;
      int fb = -1;
      bool ok = sendIcsPosition(target_id, current_test_pos, &fb);
      Serial.print("[ID "); Serial.print(target_id);
      Serial.print("] LEFT (6500) -> 返信: ");
      Serial.println(ok ? String(fb) : "TIMEOUT/NG");
    }
    else if (c == 'r' || c == 'R') {
      auto_swing = false;
      current_test_pos = 8500;
      int fb = -1;
      bool ok = sendIcsPosition(target_id, current_test_pos, &fb);
      Serial.print("[ID "); Serial.print(target_id);
      Serial.print("] RIGHT (8500) -> 返信: ");
      Serial.println(ok ? String(fb) : "TIMEOUT/NG");
    }
    else if (c == 'f' || c == 'F') {
      auto_swing = false;
      int fb = -1;
      bool ok = sendIcsPosition(target_id, 0, &fb);
      Serial.print("[ID "); Serial.print(target_id);
      Serial.print("] FREE (脱力) -> 返信: ");
      Serial.println(ok ? String(fb) : "TIMEOUT/NG");
    }
    else if (c == 's' || c == 'S') {
      auto_swing = !auto_swing;
      Serial.print("自動スイングモード: ");
      Serial.println(auto_swing ? "ON" : "OFF");
    }
    else if (c == '1') {
      target_id = 1;
      Serial.println("対象サーボを [ID 1 (RUDDER)] に変更しました。");
    }
    else if (c == '6') {
      target_id = 6;
      Serial.println("対象サーボを [ID 6 (ELEVATOR)] に変更しました。");
    }
    else if (c == '?') {
      auto_swing = false;
      scanServos();
    }
  }

  // 自動スイング動作
  if (auto_swing) {
    current_test_pos += swing_dir * 100;
    if (current_test_pos >= 9000) {
      current_test_pos = 9000;
      swing_dir = -1;
    } else if (current_test_pos <= 6000) {
      current_test_pos = 6000;
      swing_dir = 1;
    }
    int fb = -1;
    bool ok = sendIcsPosition(target_id, current_test_pos, &fb);
    Serial.print("Swing Cmd: ");
    Serial.print(current_test_pos);
    Serial.print(" | 返信: ");
    Serial.println(ok ? String(fb) : "NG");
    delay(20);
  } else {
    delay(10);
  }
}

