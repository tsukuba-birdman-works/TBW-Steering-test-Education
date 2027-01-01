# 準備：ESP32 に書き込むためのソフトを入れよう

プログラムを ESP32 に書き込む方法は2つあります。**初めての人や、急いでいる人は Arduino IDE がおすすめ**です。どちらでも、このリポジトリの `.ino` ファイルをそのまま使えます。

| | Arduino IDE | VS Code |
|---|---|---|
| 準備の簡単さ | 簡単 | 少し手間がかかる |
| 向いている人 | まず動かしたい人 | VS Code でコードを書きたい人 |

どちらの方法でも、ボードは **`ESP32 Dev Module`**、シリアルモニタの速度は **`115200`** です。

---

## 方法A：Arduino IDE

1. [Arduino IDE 2.x](https://www.arduino.cc/en/software/) をインストールして開く
2. 左の **ボードマネージャ** で `esp32` を検索し、**`esp32`（Espressif Systems）** を入れる
   - 似た名前の `Arduino ESP32 Boards` は別のものです
   - 検索に出てこないときは、「ファイル」→「基本設定」の「追加のボードマネージャのURL」に次を入れてから、もう一度検索する
     `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. 左の **ライブラリマネージャ** で、**`RTClib`（Adafruit）** を入れる（一緒に入れるか聞かれたものも全部入れる）
4. 「ファイル」→「開く」で [`27-test/00_ESP32_Check/00_ESP32_Check.ino`](../27-test/00_ESP32_Check/00_ESP32_Check.ino) を開く
5. ESP32 を USB ケーブル（データ通信対応のもの）でつなぐ
6. 「ツール」→「ボード」→「esp32」で **`ESP32 Dev Module`** を、「ツール」→「ポート」で `COM○` を選ぶ
7. **→（書き込み）** ボタンを押し、終わったらシリアルモニタを `115200` で開く

---

## 方法B：VS Code

拡張機能 **[Arduino Maker Workshop](https://marketplace.visualstudio.com/items?itemName=TheLastOutpostWorkshop.arduino-maker-workshop)** を使います。Arduino IDE を別に入れる必要はありません。

> [!NOTE]
> **どこまで試したか（2027-01-01 時点）**：この拡張機能（1.1.12）に入っているビルド用のソフトで、`01_Joystick_Test` のビルドが通ることは確認しました。**下の画面操作と ESP32 への書き込みは、公式の説明をもとに書いたもので、まだ試していません。** 違うところがあれば直してください。

1. VS Code の拡張機能（`Ctrl + Shift + X`）で `Arduino Maker Workshop` を検索して入れる（作者：TheLastOutpostWorkshop）
2. 「ファイル」→「フォルダーを開く」で、このリポジトリのフォルダを開く
3. 左のファイル一覧で、**使いたいプログラムのフォルダ**（例：`27-test/00_ESP32_Check`）を右クリックし、**`Add as Active Workspace Folder`** を選ぶ
   - このリポジトリにはプログラムがいくつもあるので、「今使うのはこれ」と教える操作です。別のプログラムを使うときも、もう一度やります
4. 左端に増えた **Arduino Maker Workshop** のアイコンを押し、次の順に設定する
   1. **Boards Manager** で **`esp32`（Espressif Systems）** を入れる（時間がかかります）
   2. **Library Manager** で **`RTClib`（Adafruit）** を入れる
   3. **Board Selection** で **`ESP32 Dev Module`** を選ぶ
   4. ESP32 をつないで、ポート（`COM○`）を選ぶ
5. **Compile** を押す（ビルド＝書き込める形に変換すること）
6. 成功したら **Upload** を押して書き込む
7. シリアルモニタは、Microsoft の拡張機能 [Serial Monitor](https://marketplace.visualstudio.com/items?itemName=ms-vscode.vscode-serial-monitor) を使い、`115200` で開く

---

## 困ったとき：`#include <Arduino.h>` が見つからないと言われる

`Arduino.h` は、手順で入れた **`esp32` のボードの中に入っているファイル**です。単体でダウンロードする必要はありません。

**まず、赤い波線だけなのか、Compile も失敗するのかを確かめてください。**

| 状況 | 原因 | 直し方 |
|---|---|---|
| 赤い波線は出るが、Compile は成功する | VS Code が、まだファイルの場所を知らない | **一度 Compile を成功させる**。成功すると場所の設定が自動で作られる。それでも消えなければ VS Code を開き直す |
| Compile も失敗する | `esp32` のボードが入っていない、またはボードを選んでいない | Boards Manager で `esp32` を入れ、Board Selection で `ESP32 Dev Module` を選ぶ |
| Compile ボタンが見当たらない、`No sketch file (.ino) found` と出る | プログラムのフォルダが選ばれていない | 手順3の `Add as Active Workspace Folder` をやり直す |
| C/C++ や Code Runner の ▷ ボタンで実行している | それはパソコン用のプログラムを作るボタンで、ESP32 には使えない | Arduino Maker Workshop の **Compile** を使う |
| 昔の記事を見て Microsoft の `Arduino` 拡張機能を入れた | 開発が終わっている | 消して、Arduino Maker Workshop を入れる |

- **`.ino` ファイルなら、`#include <Arduino.h>` は書かなくても大丈夫です。** ビルドのときに自動で足されます。書いてあっても問題ないので、消す必要もありません。
- `.cpp` ファイルを自分で作ったときは、自動では足されないので、書く必要があります。
- どうしても直らないときは、**方法A の Arduino IDE** で先に進んで大丈夫です。

### `RTClib.h` が見つからないとき

ライブラリマネージャで `RTClib`（Adafruit）を入れてください。使うのは `05_RTC_DS3231_Test` だけなので、ほかのプログラムは入れなくても動きます。

---

準備ができたら → **[ステップ1：ゼロからわかる Git & GitHub 使い方と環境準備](01_GitHub_and_Setup.md)**
