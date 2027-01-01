# ステップ2：自分の手で書いて動かす！はじめてのESP32（文字・LED・ボタンON/OFF）

完成品のプログラムを読む前に、まずは **5行~20行くらいの短いプログラムを自分の手で書いて、ESP32 を動かす練習** をしましょう！

書く場所は [`Education/practice_template/practice_template.ino`](practice_template/practice_template.ino) を使ってください（自分の `practice/名前` ブランチになっているか左下でチェック！）。

---

## 0. 書き始める前に：これだけ知っていれば書ける！基本ルール

プログラム（C++言語）を書くときの約束ごとは、最初はたったこれだけです。

1. **プログラムはすべて「半角英数字」で書く！**
   - 全角スペース「　」や全角カッコ「（）」が1つでも混ざるとエラーになります（`//` の後ろのコメントだけは日本語OK）。
2. **命令の最後には必ず `;`（セミコロン）をつける！**
   - 日本語の「。」と同じです。つけ忘れるとエラーになります。
3. **`setup()` は最初だけ1回、`loop()` はずっと繰り返し！**
4. **「箱（変数）」と「もしも（`if` 文）」**

```cpp
int count = 0;       // int  は「整数」を入れる箱
bool is_on = false;  // bool は「true(はい) / false(いいえ)」の2択を入れる箱

if (count == 10) {   // 「==」は「同じなら」という意味（「=」1個は代入になるので注意！）
  // 条件が正しいときにやること
} else {
  // そうじゃないときにやること
}
```

### ESP32 への書き込み方法（おさらい）
1. PC と ESP32 をデータ通信用USBケーブルでつなぐ。
2. VS Code（`Arduino Maker Workshop` 拡張機能）または Arduino IDE で `practice_template.ino` を開く（まだ入れていない人は [準備のページ](00_IDE_Setup.md) へ）。
   - ※初めての人は [`27-test/00_ESP32_Check`](../27-test/00_ESP32_Check/00_ESP32_Check.ino) で書き込みできるか先に確認してもOKです。
3. ボードを `ESP32 Dev Module`、ポートを `COM○` にして **書き込み（Upload）** ボタンを押す。
4. **シリアルモニタ** を開き、通信速度（Baud Rate）を **`115200`** に合わせる。

---

## 練習1：シリアルモニタに文字と数字を出してみよう

まずは配線なしで、ESP32 からパソコンの画面にメッセージを送らせてみましょう。
`practice_template.ino` に、**コピー＆ペーストではなく自分の手でタイピングして** 書き込んでみてください。

```cpp
int sec = 0; // 秒数を数える箱

void setup() {
  Serial.begin(115200); // PCとの通信スタート(115200bps)
  delay(1000);          // 1000ミリ秒(=1秒)待つ
  Serial.println("スタートしました!");
}

void loop() {
  Serial.print("経過時間: "); // print は改行しない
  Serial.print(sec);
  Serial.println(" 秒");      // println は最後に改行する

  sec = sec + 1; // 箱の中身を1増やす
  delay(1000);   // 1秒待つ
}
```

シリアルモニタに1秒ずつ `経過時間: 0 秒`、`1 秒`、`2 秒`... と出てきたら大成功です！

---

## 練習2：LED をチカチカ点滅させよう（Lチカ）

電子工作の第一歩「LED点滅（通称：Lチカ）」です。
マイコンから電気を出す（**デジタル出力**）ときは、2つの命令を使います。
- `pinMode(ピン番号, OUTPUT);` ：「このピンは電気を**出す用**に使います！」と宣言する（`setup` で1回）
- `digitalWrite(ピン番号, HIGH);` ：電気を出す（**3.3V = ON**）。`LOW` にすると電気を止める（**0V = OFF**）。

### 配線してみよう（部品がなければ基板上のLEDでもOK！）
- **まだ手元に部品がない人** ：多くの ESP32 基板には、最初から **`GPIO 2`** に小さなLEDがついています。配線なしでそのまま下のコードを試せます！
- **ブレッドボードとLEDがある人** ：以下のように **必ず抵抗（330Ω ~ 1kΩ 程度）を挟んで** つないでください（抵抗なしでLEDを直結すると、電流が流れすぎてLEDやESP32が壊れます）。

```
  ESP32 [GPIO 25] ──── [抵抗 330Ω~1kΩ] ──── (長い足 +) [LED] (短い足 -) ──── ESP32 [GND]
```
（※外付けLEDを GPIO 25 につないだ場合は、下のコードの `2` を `25` に変えてください）

### 書いて動かしてみよう

```cpp
int led_pin = 2; // 外付けLEDならつないだピン番号(例: 25)に変える

void setup() {
  pinMode(led_pin, OUTPUT); // LEDのピンを「出力」に設定
}

void loop() {
  digitalWrite(led_pin, HIGH); // LEDをON!
  delay(500);                  // 0.5秒(500ミリ秒)待つ
  digitalWrite(led_pin, LOW);  // LEDをOFF!
  delay(500);                  // 0.5秒待つ
}
```

### ミニ課題1
`delay()` の数字を書き換えて、**「0.1秒だけピカッと光って、0.9秒消える（灯台のような光り方）」** に改造してみましょう！

---

## 練習3：ボタンの ON / OFF を読み取ろう！

いよいよ一番大事な **「ボタン（スイッチ）の読み取り」** です！操舵システムでもトリムスイッチの読み取りにまったく同じ仕組みを使っています。

### スイッチのつなぎ方と `INPUT_PULLUP` のヒミツ
スイッチを読むときは、`pinMode(ピン番号, INPUT_PULLUP);` を使います。

```
  ESP32内部 3.3V
       │
    [内蔵抵抗] ← INPUT_PULLUP と書くと自動でつながる
       │
  [ボタンピン] ────── [スイッチ] ────── ESP32 [GND (0V)]
```

ここが初心者が一番びっくりするポイントです！
- スイッチを **離しているとき** ：内蔵抵抗から 3.3V が来ているので **`HIGH`** になる
- スイッチを **押しているとき** ：GND（0V）とつながるので **`LOW`** になる

つまり、**「`digitalRead(ピン番号) == LOW` のときが、ボタンが押されているとき！」** です。

### 配線してみよう
- **手元にスイッチがない人** ：ESP32 基板の上にある **`BOOT` ボタン** が実は **`GPIO 0`** につながっています！配線なしで `btn_pin = 0;` にすればそのまま実験できます。
- **ブレッドボードとスイッチがある人** ：スイッチの片足を **`GPIO 16`**、もう片足を **`GND`** につなぎ、`btn_pin = 16;` にしてください（操舵本番のトリムスイッチと同じピンです。ただし本番の基板は 3.3V 側につなぐ作りです）。

### 書いて動かしてみよう（押している間だけLEDが光る）

```cpp
int led_pin = 2;  // LEDのピン
int btn_pin = 0;  // 基板上のBOOTボタンなら 0、外付けスイッチなら 16

void setup() {
  Serial.begin(115200);
  pinMode(led_pin, OUTPUT);
  pinMode(btn_pin, INPUT_PULLUP); // 内部プルアップ付きの「入力」に設定!
}

void loop() {
  int state = digitalRead(btn_pin); // ボタンの状態を読む (HIGH か LOW)

  if (state == LOW) {
    // 押されているとき!
    digitalWrite(led_pin, HIGH);
    Serial.println("ボタン ON!");
  } else {
    // 離されているとき!
    digitalWrite(led_pin, LOW);
    Serial.println("ボタン OFF");
  }

  delay(100); // 0.1秒ごとにチェック
}
```

ボタンを押している間だけ LED が光り、画面に `ボタン ON!` と出ましたか？

---

## 練習4：【力試し課題】自分で考えて書いてみよう！

ここからは解答をすぐに見ずに、少し考えて書いてみましょう。分からなくなったら「ヒント・解答例を見る」をクリックしてください！

### 課題A：ボタンを押した「回数」を数えるプログラムを作ろう
練習3のままだと、ボタンを1秒間押しっぱなしにしただけで10回も `ON!` と出てしまいます。
そうではなく、**「指でカチッと1回押すごとに `1回押されました`、`2回押されました`... と1ずつ増えるカウンター」** を作ってみましょう！

- **考え方のヒント** ：`bool last_pressed = false;` という箱を用意して「さっき（1つ前のループ）押されていたか」を覚えておきます。「**さっきは押されていなかったのに、今は押されている瞬間**」だけ数を1増やせばOKです！

<details>
<summary>クリックして課題Aの解答例を見る</summary>

```cpp
int led_pin = 2;
int btn_pin = 0; // 外付けなら 16

int count = 0;             // 押された回数
bool last_pressed = false; // 前回のループで押されていたか

void setup() {
  Serial.begin(115200);
  pinMode(led_pin, OUTPUT);
  pinMode(btn_pin, INPUT_PULLUP);
}

void loop() {
  bool now_pressed = (digitalRead(btn_pin) == LOW); // 今押されているなら true

  // 「前回は押されていなくて(false)、今は押されている(true)」瞬間だけ!
  if (now_pressed == true && last_pressed == false) {
    count = count + 1;
    Serial.print("ボタンが ");
    Serial.print(count);
    Serial.println(" 回押されました!");
  }

  last_pressed = now_pressed; // 今の状態を「前回の状態」としてメモしておく
  delay(20);                  // チャタリング(接点の微振動)を避けるため20ミリ秒待つ
}
```
</details>

---

### 課題B：押すたびに ON / OFF が切り替わる「トグルスイッチ」を作ろう
部屋の電気のスイッチのように、**「1回カチッと押して指を離しても LED がつきっぱなしになり、もう1回押すと LED が消える」** プログラムを作ってみましょう！

- **考え方のヒント** ：課題Aの「押された瞬間」の `if` 文の中で、`bool led_on = false;` の中身を反対（`led_on = !led_on;` ※ `!` は「逆にする」記号）に入れ替えます。

<details>
<summary>クリックして課題Bの解答例を見る</summary>

```cpp
int led_pin = 2;
int btn_pin = 0; // 外付けなら 16

bool led_on = false;       // いまLEDを点けるモードかどうか
bool last_pressed = false; // 前回押されていたか

void setup() {
  Serial.begin(115200);
  pinMode(led_pin, OUTPUT);
  pinMode(btn_pin, INPUT_PULLUP);
}

void loop() {
  bool now_pressed = (digitalRead(btn_pin) == LOW);

  // 押された瞬間だけモードを反転させる!
  if (now_pressed == true && last_pressed == false) {
    led_on = !led_on; // false なら true に、true なら false に変える

    if (led_on) {
      digitalWrite(led_pin, HIGH);
      Serial.println("ライト ON (点灯モード)");
    } else {
      digitalWrite(led_pin, LOW);
      Serial.println("ライト OFF (消灯モード)");
    }
  }

  last_pressed = now_pressed;
  delay(20);
}
```
</details>

---

## 書けたら GitHub に Push しよう！

課題Aや課題Bが動いたら、ステップ1で覚えた手順で **`practice/あなたの名前` ブランチに Commit & Push** してみましょう！自分の書いたコードが GitHub に残ると達成感がありますよ。

次は、ON/OFF の2択だけでなく「ジョイスティックの傾き」のような連続する数字を扱う練習に進みます！
→ **[ステップ3：アナログ値（ジョイスティック）と角度計算を書く練習](03_Analog_and_Map_Practice.md)**
