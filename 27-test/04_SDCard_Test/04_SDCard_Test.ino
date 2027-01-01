/*
  04_SDCard_Test.ino
  SDカードモジュール単体テストプログラム
  
  [目的]
  - SPI接続のSDカードが正常に初期化できるか確認する。
  - テストファイルの作成、データ書き込み、読み出しが正常に動作するか確認する。
  
  [ピン配置 (ESP32 VSPI標準)]
  - CS   : GPIO 5
  - SCK  : GPIO 18
  - MISO : GPIO 19
  - MOSI : GPIO 23
  - 電源 : 3.3V / 5V (モジュールの仕様に合わせる)
  - GND  : GND
  
  [シリアルモニタ]
  - 115200 bps
*/

#include <SPI.h>
#include <SD.h>

#define SD_CS_PIN 5

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n==================================");
  Serial.println("  04. SD Card Read/Write Test");
  Serial.println("==================================");

  Serial.print("SDカードを初期化中 (CS pin: ");
  Serial.print(SD_CS_PIN);
  Serial.println(")...");

  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("[ERROR] SDカードの初期化に失敗しました。");
    Serial.println("考えられる原因:");
    Serial.println(" 1. SDカードが奥まで挿さっていない");
    Serial.println(" 2. 配線不良 (CS:5, SCK:18, MISO:19, MOSI:23)");
    Serial.println(" 3. FAT32 形式でフォーマットされていない (exFAT等の場合)");
    Serial.println(" 4. 電源容量不足");
    return;
  }
  Serial.println("[OK] SDカードの初期化に成功しました！");

  uint8_t cardType = SD.cardType();
  Serial.print("カード種別: ");
  if (cardType == CARD_MMC) Serial.println("MMC");
  else if (cardType == CARD_SD) Serial.println("SDSC");
  else if (cardType == CARD_SDHC) Serial.println("SDHC");
  else Serial.println("UNKNOWN");

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("カード容量: %llu MB\n", cardSize);

  // ファイル書き込みテスト
  const char* testFileName = "/test_tbw.txt";
  Serial.print("テストファイル作成・書き込み中: ");
  Serial.println(testFileName);

  File file = SD.open(testFileName, FILE_WRITE);
  if (!file) {
    Serial.println("[ERROR] ファイルのオープンに失敗しました。");
    return;
  }
  file.println("TBW27 Steering System - SD Card Test OK!");
  file.println("Timestamp: " + String(millis()) + " ms");
  file.close();
  Serial.println("[OK] ファイル書き込み完了。");

  // ファイル読み出しテスト
  Serial.println("ファイル読み出し内容確認:");
  file = SD.open(testFileName, FILE_READ);
  if (!file) {
    Serial.println("[ERROR] ファイルの読み出しオープンに失敗しました。");
    return;
  }
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
  Serial.println("\n[OK] SDカードの単体テストが正常に完了しました。");
}

void loop() {
  // テスト完了後は待機
  delay(1000);
}

