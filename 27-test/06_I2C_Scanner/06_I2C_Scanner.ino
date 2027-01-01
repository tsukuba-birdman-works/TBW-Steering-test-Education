/*
  06_I2C_Scanner.ino
  I2Cバすすスキャンテストプログラム
  
  [目的]
  - ESP32のI2Cバス(GPIO21: SDA, GPIO22: SCL)に接続されているデバイスのアドレスを検出する。
  - DS3231 (通常 0x68) や搭載EEPROM (通常 0x57) が電気的に正しく応答しているか一発で切り分けできます。
  
  [ピン配置]
  - SDA : GPIO 21
  - SCL : GPIO 22
  - GND : GND
  
  [シリアルモニタ]
  - 115200 bps
*/

#include <Wire.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();

  Serial.println("\n==================================");
  Serial.println("  06. I2C Bus Scanner (ESP32)");
  Serial.println("==================================");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("I2Cデバイスをスキャン中...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("  [発見!] I2Cアドレス 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);

      if (address == 0x68) {
        Serial.print("  -> DS3231 (RTC)");
      } else if (address == 0x57) {
        Serial.print("  -> AT24C32 (RTCモジュール上のEEPROM)");
      }
      Serial.println();
      nDevices++;
    } else if (error == 4) {
      Serial.print("  [ERROR] アドレス 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("  I2Cデバイスは見つかりませんでした。プルアップ抵抗や配線を確認してください。\n");
  } else {
    Serial.print("スキャン完了: ");
    Serial.print(nDevices);
    Serial.println(" 個のデバイスを検出しました。\n");
  }

  delay(5000);
}

