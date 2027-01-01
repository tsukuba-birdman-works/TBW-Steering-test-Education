# TBW 電装班（操舵担当）初学者教育カリキュラム

ようこそ電装班・操舵パートへ！
この `Education` フォルダは、プログラミングやマイコン、GitHub に初めて触れる人でも、ゼロから順番に手を動かして学べる教材です。

最初は **「GitHub の使い方」** と **「LED点滅やボタンのON/OFFなどの短いプログラムを自分で書く練習」** から始まり、少しずつステップアップして最終的に本番の操舵プログラム（[`27_Steering`](https://github.com/tsukuba-birdman-works/TBW-steering/tree/main/27_Steering)）を理解・運用できるようになります。

---

> [!NOTE]
> テスト用の `27-test` と教材はこのリポジトリに、本番の `27_Steering` は別のリポジトリ [TBW-steering](https://github.com/tsukuba-birdman-works/TBW-steering) にあります。

---

## 古い基板のままの説明

後半の教材には、今の基板（Steering_27 / Servo_27 / Trim_27）と合わない説明が残っています。**しくみの勉強として読み、配線は [27-test の README](../27-test/README.md) に合わせてください。**

| 場所 | 教材の説明 | 今の基板 |
|---|---|---|
| ステップ5・6・7 | `GPIO 27`（DIR）で送信と受信を切り替える | 切り替えはしない。GPIO 27 は未接続 |
| ステップ5・7 | RS485 は A・B の2本を、行きと帰りで交代で使う | MAX3490 を使い、行きと帰りで別々の2本ずつ。Steering_27 と Servo_27 をストレート結線の LAN ケーブルでつなぐ |
| ステップ5・このページの図 | 近藤科学の ICS変換基板を通す | Servo_27 基板の中で1本の信号線に合流する |
| ステップ5・7 | 両端に 120Ω の終端抵抗を入れる | 基板に 100Ω が載っているので追加不要 |
| ステップ4・5・7・このページ | サーボ電源は 6〜11.1V くらい | 3セル LiPo（公称 11.1V、満充電 12.6V） |

---

## 学習ロードマップ（全7ステップ）

### 【前半】基礎トレーニング編（まずはここから！GitHub ＆ 自分で書く練習）
最初は難しい通信や完成品コードは使いません。自分の練習ブランチを作り、[`practice_template.ino`](practice_template/practice_template.ino) に数行〜20行ほどの簡単なプログラムを **自分の手で書いて動かす** ところから始めます。

| ステップ | ファイル | 学ぶこと・やること | 使うスケッチ |
|---|---|---|---|
| **準備** | [00_IDE_Setup.md](00_IDE_Setup.md) | **Arduino IDE / VS Code の入れ方**、`Arduino.h` が見つからないときの直し方 | `27-test/00_ESP32_Check` |
| **ステップ1** | [01_GitHub_and_Setup.md](01_GitHub_and_Setup.md) | **Git / GitHub の基本操作**（Clone, Branch, Commit, Push）と ESP32 書き込み準備 | `27-test/00_ESP32_Check` |
| **ステップ2** | [02_First_Coding_LED_and_Button.md](02_First_Coding_LED_and_Button.md) | **はじめてのコード書き練習**：文字表示、Lチカ、**ボタンのON/OFF読み取り**、回数カウント・トグルスイッチ作成 | [`practice_template.ino`](practice_template/practice_template.ino) |
| **ステップ3** | [03_Analog_and_Map_Practice.md](03_Analog_and_Map_Practice.md) | **ジョイスティックと計算の練習**：アナログ入力（`0~4095`）、中立のあそび判定、`map()` でサーボ角度へ変換するプログラム作成 | [`practice_template.ino`](practice_template/practice_template.ino) |

---

### 【後半】27代 操舵システム実践編（機体用の部品テストと本番コード読解）
基礎が身についたら、実際の機体で使う各パーツを [`27-test`](../27-test/) で1つずつテストし、本番プログラムの仕組みと機体調整方法を学びます。

```mermaid
flowchart LR
  P["パイロット操作<br/>(ジョイスティック / スイッチ)"] --> ESP["マイコン (ESP32)<br/>計算・安全処理"]
  ESP == "RS485 通信線<br/>(コックピット~尾翼の長距離)" ==> Tail["ICS変換基板 + 近藤サーボ<br/>(ラダー / エレベーター)"]
  ESP --> Log["SDカード + 時計(RTC)<br/>(フライトログ記録)"]
```

| ステップ | ファイル | 学ぶこと・やること | 使うテストプログラム（`27-test`） |
|---|---|---|---|
| **ステップ4** | [04_Noise_and_Input_Test.md](04_Noise_and_Input_Test.md) | ESP32の3.3Vルール、チャタリング対策、ADCノイズ除去フィルタと断線フェイルセーフ | `01_Joystick_Test`<br/>`02_TrimSwitch_Test` |
| **ステップ5** | [05_Servo_ICS_and_RS485.md](05_Servo_ICS_and_RS485.md) | 近藤科学サーボ（ICS通信）のしくみ、なぜ長距離にRS485を通すのか、サーボID書き込みと電源分離 | `07_Ics_IdWriter`<br/>`03_IcsServo_RS485_Test` |
| **ステップ6** | [06_Logger_SPI_I2C_EEPROM.md](06_Logger_SPI_I2C_EEPROM.md) | マイコン3大通信（UART/I2C/SPI）、時計(RTC)とSDログ記録、設定を記憶するEEPROM | `06_I2C_Scanner`<br/>`05_RTC_DS3231_Test`<br/>`04_SDCard_Test` |
| **ステップ7** | [07_Code_Reading_and_Operation.md](07_Code_Reading_and_Operation.md) | 本番コード（`27_Steering`）の全体構造、シリアルコマンドでの舵角・トリム調整、トラブル切り分け | `27_Steering`（本番用） |

---

## 電装作業で一番大切にしてほしい3つの鉄則

> [!IMPORTANT]
> **1. いきなり全部をつないで動かさない！**
> 動かなかったときに原因が分からなくなります。必ず1つずつ単体でテストしてから組み合わせましょう。
>
> **2. 電源を入れる前に「3.3V」と「GND」を指差し確認！**
> ESP32 は **3.3V** で動きます。ピンに 5V やサーボ電源（7.4V~11.1V）が触れると一瞬で壊れます。
>
> **3. GitHub では必ず「自分のブランチ」を作って作業する！**
> 本番用の `main` ブランチを直接書き換えないようにしましょう。自分の練習用ブランチなら、どれだけ失敗しても安心です！

それでは、まずは **[ステップ1：ゼロからわかる Git & GitHub 使い方と環境準備](01_GitHub_and_Setup.md)** からスタートしましょう！
