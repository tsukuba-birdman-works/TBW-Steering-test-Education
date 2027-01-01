# ステップ3：アナログ値（ジョイスティック）と角度計算を書く練習

ステップ2では「ON か OFF か（デジタル）」を扱いました。
このステップでは、ジョイスティックのように **「どれくらい傾いているか」を数値で読み取り、サーボの目標角度へと変換するプログラム** を自分の手で書いてみましょう！

> **ここで書くプログラムが理解できれば、実は本番の操舵プログラムの半分以上はもう読めるようになります！**

---

## 1. 練習1：ジョイスティックの値を読み取って表示しよう

ジョイスティックの中には可変抵抗（ボリューム）が入っており、傾きに応じて **0V ~ 3.3V** の電圧が出てきます。
ESP32 の `analogRead(ピン番号)` を使うと、この電圧を **`0` ~ `4095`（4096段階）の整数** として読み取れます（※ `pinMode` は書かなくてOKです）。

### 配線してみよう
> [!CAUTION]
> ジョイスティックの電源（VCC / +5V と書いてある端子でも）は、必ず ESP32 の **`3V3`（3.3V）ピン** につないでください！5V につなぐと ESP32 に 5V が入って壊れます。

- ジョイスティック **VCC** → ESP32 **`3V3`**（3.3V）
- ジョイスティック **GND** → ESP32 **`GND`**
- ジョイスティック **VRx（X軸）** → ESP32 **`GPIO 34`**

### 自分で書いて動かしてみよう
[`practice_template.ino`](practice_template/practice_template.ino) を以下のように書き換えて、スティックを動かしてみましょう！

```cpp
int joy_pin = 34; // ジョイスティックをつないだピン

void setup() {
  Serial.begin(115200);
}

void loop() {
  int val = analogRead(joy_pin); // 0 ~ 4095 の数字を読む
  Serial.println(val);
  delay(100);
}
```

- 手を離しているとき（真ん中）はいくつくらいの数字が出ますか？（だいたい `1800` ~ `2100` 付近になるはずです。この数字をメモしておきましょう！）
- 左端・右端に倒したときはいくつになりますか？

---

## 2. 練習2：「左・真ん中・右」を判定するプログラムを書こう

手を離していても、数字が `1880` → `1885` → `1878` のように少し揺れることに気づいたと思います。
そのため、ピッタリ1つの数字ではなく **「真ん中 ± 100 の範囲に入っていたらニュートラル（中立）とみなす」** という **あそび（デッドゾーン）** を作ります。

### 【課題A】自分で書いてみよう！
さっきメモしたあなたのジョイスティックの真ん中の値（例：`1900`）を使って、以下のように動くプログラムを書いてみましょう。
- 真ん中 ± 100 より **小さい** とき → シリアルモニタに `"LEFT (左)"` と出し、LED（`GPIO 2`）を光らせる
- 真ん中 ± 100 の **間にある** とき → シリアルモニタに `"NEUTRAL (中立)"` と出し、LEDを消す
- 真ん中 ± 100 より **大きい** とき → シリアルモニタに `"RIGHT (右)"` と出し、LEDを光らせる

<details>
<summary>クリックして課題Aの解答例を見る</summary>

```cpp
int joy_pin = 34;
int led_pin = 2;

int center = 1900; // ★自分のスティックの真ん中の値に変えよう!
int margin = 100;  // 真ん中の「あそび」の幅

void setup() {
  Serial.begin(115200);
  pinMode(led_pin, OUTPUT);
}

void loop() {
  int val = analogRead(joy_pin);

  if (val < center - margin) {
    digitalWrite(led_pin, HIGH);
    Serial.println("LEFT (左)");
  } else if (val > center + margin) {
    digitalWrite(led_pin, HIGH);
    Serial.println("RIGHT (右)");
  } else {
    digitalWrite(led_pin, LOW);
    Serial.println("NEUTRAL (中立)");
  }

  delay(100);
}
```
</details>

---

## 3. 練習3：操舵の心臓部！`map()` と `constrain()` で角度に変換しよう

スティックの `0 ~ 4095` という数字を、サーボモーターへの指令値（たとえば近藤サーボの ICS値 `3500 ~ 11500`、真ん中 `7500`）に変換したいとき、便利な関数が2つあります。

### ① `map(今の値, 入力の最小, 入力の最大, 出力の最小, 出力の最大)`
ある範囲の数字を、別の範囲の数字へ **比例計算（割り算と掛け算）でぴったり変換** してくれます。
- 例：`map(val, 0, 4095, 3500, 11500)` と書くと、`0` のとき `3500`、真ん中のとき `7500`、`4095` のとき `11500` に変換してくれます！

### ② `constrain(値, 最小リミット, 最大リミット)`
数字がリミットを超えないように **安全枠で挟み撃ち（制限）** してくれます。
- `map()` は実は、入力範囲を超えた数字が入るとリミットを突き抜けて計算し続けてしまいます。万が一の異常値でも舵が壊れないよう、必ず `constrain()` で上限・下限を守るのが電装の鉄則です！

### 【課題B】本番そっくりの角度計算プログラムを書いてみよう！
課題Aを発展させて、ジョイスティックの入力 `val` から、サーボに送る目標値 `target_pos`（左最大 `5000`、中立 `7500`、右最大 `10000`）を計算して画面に表示するプログラムを書いてみましょう！

- `val` が `center - margin` 以下のとき ：`0` ~ `(center - margin)` を `5000` ~ `7500` に `map` する
- `val` が中立範囲のとき ：ピタッと `7500` にする
- `val` が `center + margin` 以上のとき ：`(center + margin)` ~ `4095` を `7500` ~ `10000` に `map` する
- 最後に `constrain(target_pos, 5000, 10000)` で安全制限をかけて表示する！

<details>
<summary>クリックして課題Bの解答例を見る</summary>

```cpp
int joy_pin = 34;

int center = 1900; // 自分のスティックの中立値
int margin = 100;  // あそび

int left_pos    = 5000;  // 左いっぱいのサーボ目標値
int neutral_pos = 7500;  // 真ん中のサーボ目標値
int right_pos   = 10000; // 右いっぱいのサーボ目標値

void setup() {
  Serial.begin(115200);
}

void loop() {
  int val = analogRead(joy_pin);
  val = constrain(val, 0, 4095); // 入力を安全範囲に制限

  int target_pos = neutral_pos;

  if (val <= center - margin) {
    target_pos = map(val, 0, center - margin, left_pos, neutral_pos);
  } else if (val >= center + margin) {
    target_pos = map(val, center + margin, 4095, neutral_pos, right_pos);
  } else {
    target_pos = neutral_pos;
  }

  // 出力も必ずリミット内に制限!
  target_pos = constrain(target_pos, left_pos, right_pos);

  Serial.print("スティック入力: ");
  Serial.print(val);
  Serial.print("  -->  サーボ目標値: ");
  Serial.println(target_pos);

  delay(50);
}
```
</details>

---

## おめでとうございます！基礎トレーニング完了です！

実は、いま課題Bであなたが書いたプログラムは、本番コード [`27_Steering/SteeringFunctions.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/SteeringFunctions.ino) にある `input_to_ics_pos()` と **まったく同じ考え方** です！

書けたら忘れずに自分の練習ブランチに **Commit & Push** しておきましょう。

ここからは **「後半：27代 操舵システム実践編」** に入ります。実際の飛行機に載せるために追加されているノイズ対策・RS485長距離通信・近藤サーボ・SDロガーを1つずつ体験していきましょう！

→ **[ステップ4：実機の入出力とノイズ・断線対策（`27-test` 実践）](04_Noise_and_Input_Test.md)**
