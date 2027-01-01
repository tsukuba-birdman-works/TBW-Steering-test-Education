# ステップ7：本番プログラム（`27_Steering`）の読み方と機体調整

ステップ1~ステップ6で学んだすべての要素が合体したものが、本番用の [`27_Steering`](https://github.com/tsukuba-birdman-works/TBW-steering/tree/main/27_Steering) フォルダです。
この章では、複数ファイルに分かれたプログラムの読み方と、実際の機体での調整・トラブル対処法を学びます。

---

## 1. どのファイルに何が書いてあるの？（早見表）

Arduino では、同じフォルダに複数の `.ino` ファイルを置くと、コンパイルするときに自動で1つに合体してくれます。「役割ごと」にファイルを分けることで読みやすくしています。

| ファイル名 | 役割 | こんなときに開く！ |
|---|---|---|
| [`property.h`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/property.h) | **設定まとめ・設計図** | ピン番号を変えたい、サーボIDを変えたい、ノイズ対策の強さを変えたいとき |
| [`27_Steering.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/27_Steering.ino) | **全体の司令塔（`setup` / `loop`）** | ジョイスティックの中立値・最小最大値を変えたい、サーボの回転方向（`reverse`）を反転したいとき |
| [`SteeringFunctions.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/SteeringFunctions.ino) | **操舵の計算・EEPROM** | スティック入力から舵角を計算する式や、トリムスイッチの優先順位を確認したいとき |
| [`IcsServo.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/IcsServo.ino) | **近藤サーボ・RS485通信** | ICSの3バイト送受信や、通信エラー判定の仕組みを見たいとき |
| [`SerialFunctions.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/SerialFunctions.ino) | **PCからのコマンド受付** | シリアルモニタからの調整コマンド（`rr`, `en`, `st` など）を増やしたい・確認したいとき |
| [`Steering_SDLogger.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/Steering_SDLogger.ino) | **SDカード・時計ログ** | CSVに記録する項目や記録間隔（200ms）を変えたいとき |

---

## 2. コードを読むカギ：「構造体（`ServoSet`）」とは？

[`property.h`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/property.h) を見ると、`ServoSet` という大きなまとまり（**構造体**）が定義されています。
ラダーもエレベーターも、「サーボID」「最小パルス」「最大パルス」「スティック中立値」「EEPROM保存先」など、**持っておきたい情報の種類はまったく同じ** です。

もし構造体を使わないと、`rudder_up_val`, `elevator_up_val` ... と変数が何十個も増えてぐちゃぐちゃになります。そこで「サーボ1台分のプロフィール帳（`ServoSet`）」を作り、[`27_Steering.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/27_Steering.ino) の冒頭で

```cpp
ServoSet rudder;    // ラダー用のプロフィール帳
ServoSet elevator;  // エレベーター用のプロフィール帳
```

と2つ作ることで、同じ関数をラダーにもエレベーターにもスッキリ使い回せるようにしています。

---

## 3. メインループ（`loop()`）の10ミリ秒ごとの流れ

飛行中、ESP32 の中では **10ミリ秒（0.01秒＝1秒間に100回）** ごとに次の処理が正確に回っています。

```mermaid
flowchart TD
  Start["loop() 開始"] --> Cmd["① PCからシリアルコマンドが来ていたら処理<br/>update_steer_info_from_Serial()"]
  Cmd --> Timer{"② 前回の制御から<br/>10ms 経った？"}
  Timer -- "まだ" --> Log
  Timer -- "10ms経った！" --> JoyR["③ ラダーのスティックを読む<br/>(10回平均 + なまし + 断線監視)"]
  JoyR --> MoveR["④ ラダーの目標ICS値を計算(3500~11500)<br/>RS485で送信 & サーボから現在位置を受信"]
  MoveR --> JoyE["⑤ エレベーターのスティックと<br/>トリムスイッチ(チャタリング除去)を読む"]
  JoyE --> MoveE["⑥ エレベーターの目標ICS値を計算<br/>RS485で送信 & サーボから現在位置を受信"]
  MoveE --> Log{"⑦ 前回のログ保存から<br/>200ms 経った？"}
  Log -- "200ms経った！" --> WriteSD["⑧ SDカードにCSVを1行書き込む"]
  Log -- "まだ" --> Start
  WriteSD --> Start
```

### なぜ「パルス幅(us)」と「ICS値(3500~11500)」の2つが出てくるの？
- 先輩たちから引き継いだ調整コマンドは、`1500`（真ん中）や `830`~`2220` のような **パルス幅（マイクロ秒）** の方が人間にとって直感的に分かりやすいため、設定値やシリアルコマンドはパルス幅のままにしています。
- ただし、実際にサーボへ送るときに整数のパルス幅で丸めてしまうと動きがカクつくため、[`SteeringFunctions.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/SteeringFunctions.ino) の `input_to_ics_pos()` で **直接 8000段階（`パルス幅 × 5` 相当の細かさ）で計算してサーボを滑らかに動かしています**。

---

## 4. 機体での舵角調整・トリム設定の手順

機体にサーボとリンケージ（ロッドやワイヤー）を組み付けたら、PCをUSBでつなぎ、シリアルモニタ（`115200` bps）から舵角を合わせます。

> [!WARNING]
> **最初はリンケージ（ホーン）を外した状態で電源を入れること！**
> いきなり機体の舵とつないだまま電源を入れると、初期位置がズレていた場合にサーボが無理やり動いて翼やリンケージを壊す恐れがあります。必ず最初はサーボ単体でニュートラル（真ん中）を出してからホーンを取り付けてください。

### ステップ1：スティックと回転方向の確認
1. `01_Joystick_Test` で測ったスティックの `Min` / `Center` / `Max` を [`27_Steering.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/27_Steering.ino) の `input_min_val`, `input_neutral_val`, `input_max_val` に入れて書き込みます。
2. スティックを動かしてみて、舵が逆向きに動く場合は [`27_Steering.ino`](https://github.com/tsukuba-birdman-works/TBW-steering/blob/main/27_Steering/27_Steering.ino) の `rudder.reverse` または `elevator.reverse` を `true` に変えます。

### ステップ2：シリアルコマンドで角度を微調整する
シリアルモニタからコマンドを送ると、その場で角度が更新され、**自動的に EEPROM にも保存** されます（※飛行中には絶対に送らないでください）。

| やりたいこと | 送るコマンド例 | 意味 |
|---|---|---|
| **今の状態と通信品質を見る** | **`st`** | 設定値一覧と、サーボの通信成功/エラー回数を表示 |
| ラダーのニュートラルを合わせる | `rn1500` | ラダー中立を 1500us 相当に設定 |
| ラダーの最大切れ角（右 / 左） | `rr1900` / `rl1100` | 右最大を 1900、左最大を 1100 に設定 |
| エレベーターのニュートラル | `en1500` | エレベーター中立を 1500 に設定（トリム固定も解除） |
| エレベーターの最大切れ角（上 / 下） | `eu1850` / `ed1150` | 上最大を 1850、下最大を 1150 に設定 |
| トリムUP / DOWN の角度設定 | `etu1580` / `etd1420` | トリムスイッチを押したときの角度を設定（固定テスト） |

*(※ `etu` / `etd` を送ると確認用にそのトリム角度で固定されます。確認が終わったら必ず `en1500` のようにニュートラルコマンドを送って固定を解除してください)*

---

## 5. 困ったときのトラブル解決ガイド

動かないときは、慌てずに次の表で原因を切り分けましょう！

> [!WARNING]
> **この表には、古い基板のままの説明があります。** 今の基板では次のように読みかえてください。
> - サーボ用電源は 6~11V ではなく、**3セル LiPo（満充電 12.6V）**
> - `A` と `B` の逆ではなく、**LAN ケーブルがストレート結線か**、新旧の基板を混ぜていないかを確認する
> - `GPIO 27 (DIR)` は使っていないので、プルダウン抵抗の確認は不要
> - 終端抵抗は基板に 100Ω が載っているので、120Ω の追加は不要

| 症状 | 原因の候補とチェックすること |
|---|---|
| **サーボがピクリとも動かない・`NO RESPONSE` が出る** | 1. サーボ用電源（6~11V）が入っているか？<br/>2. ESP32とサーボ電源の **GNDどうし** がつながっているか？<br/>3. RS485の `A` と `B` が逆になっていないか？<br/>4. サーボに ID 1 と ID 6 が書き込まれているか？（`03_IcsServo_RS485_Test` の `?` でスキャン！） |
| **電源を入れた瞬間だけ動かないことがある** | 近藤サーボは電源ON時の信号線の状態でモードを判定します。RS485の線が浮かないようバイアス抵抗や `GPIO 27 (DIR)` の 10kΩ プルダウン抵抗が入っているか確認してください。 |
| **`st` で見ると動くけど `err`（エラー数）がどんどん増える** | 1. ツイストペア線を使っているか？<br/>2. 両端に 120Ω の終端抵抗が入っているか？<br/>3. モーターや電源線と通信線を束ねていないか？ |
| **舵を急に切ると ESP32 が再起動する** | サーボの突入電流による電圧降下です。ESP32とサーボの電源が分かれているか、サーボ近くに電解コンデンサ（470~1000uF）が入っているか確認してください。 |
| **手を離しているのに舵が勝手にフル舵角になる** | ジョイスティックの GND 線または電源線が抜けかけています！コネクタの抜け止めを確認し、`01_Joystick_Test` で値を見てください。 |

---

## 初学者カリキュラム卒業チェックリスト

最後に、ここまで学んだことを振り返ってみましょう。すべてチェックがつけば、あなたはもう立派な操舵電装担当です！

- [ ] VS Code（または Arduino IDE）から ESP32 にプログラムを書き込み、シリアルモニタ（115200bps）が読める
- [ ] Git で直接 `main` を触らず、作業用ブランチを作ってコミットできる
- [ ] `27-test` のテストプログラムを使って、ジョイスティック・スイッチ・サーボ・SD・RTC を1つずつ単体テストできる
- [ ] ESP32 だけで新しい近藤サーボの ID を書き換えられる（`07_Ics_IdWriter`）
- [ ] なぜサーボ電源とマイコン電源を分けるのか、なぜRS485を使うのかを後輩に説明できる
- [ ] `st` コマンドで通信エラーが増えていないか確認し、舵角の微調整ができる

お疲れさまでした！安全第一で最高のフライトを支えましょう！

