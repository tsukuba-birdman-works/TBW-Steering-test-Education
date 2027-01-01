# TBW-Steering-test-Education

電装班の操舵で使う、**部品の動作テスト**と**新入生向けの練習教材**を置いているリポジトリです。
機体に載せる本番のプログラムは、別のリポジトリ [TBW-steering](https://github.com/tsukuba-birdman-works/TBW-steering) にあります。

## どこを見ればいい？

| やりたいこと | 見る場所 |
|---|---|
| プログラミングや GitHub を初めて触る | [Education](Education/README.md) のステップ1から順番に |
| Arduino IDE や VS Code の準備をしたい | [Education/00_IDE_Setup.md](Education/00_IDE_Setup.md) |
| ESP32 に書き込めるかだけ確かめたい | [27-test/00_ESP32_Check](27-test/README.md#0-00_esp32_checkesp32単体-接続書き込みチェック)（配線なしでできる） |
| 部品が動くか1つずつ確かめたい | [27-test](27-test/README.md) |
| 本番の操舵プログラムを見たい・直したい | [TBW-steering の 27_Steering](https://github.com/tsukuba-birdman-works/TBW-steering/tree/main/27_Steering) |

## フォルダの中身

```
TBW-Steering-test-Education/
├── 27-test/      部品ごとの動作テスト（27代の基板用、00〜07 の8個）
└── Education/    練習用の教材（準備とステップ1〜7）
    └── practice_template/    練習で自分のコードを書く場所
```

> [!WARNING]
> **`27-test` は実機未確認です（2027-01-01 時点）。**
> 新しい基板（Steering_27 / Servo_27 / Trim_27 / JOYstick）に合わせてありますが、確認したのはビルドが通ることだけです。**必ず舵を外した状態で試してください。** 実機で確認できたら、この欄と [27-test の README](27-test/README.md) を更新してください。

> [!NOTE]
> `Education` の後半には、**古い基板のままの説明**が残っています。どこが古いかは [Education の README](Education/README.md#古い基板のままの説明) にまとめてあります。配線するときは `27-test` の README のほうを見てください。

## 準備するもの

- ESP32 と、データ通信ができる USB ケーブル
- **Arduino IDE** または **VS Code**。入れ方と、`Arduino.h` が見つからないときの直し方は [準備のページ](Education/00_IDE_Setup.md) にあります

## このリポジトリのルール

- `main` を直接書き換えず、自分のブランチを作って作業する（練習は `practice/自分の名前`）
- 次の代のテストを作るときは、`28-test` のように **`[代]-test`** フォルダを新しく作る
- `.ino` ファイルは、**同じ名前のフォルダ**に入れる（Arduino の決まり。名前が違うと開けない）
