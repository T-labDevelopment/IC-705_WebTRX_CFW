# WebTRX-IC705-Native — v0.1.0-probe

IC-705 内蔵 WLAN から WebTRX 管理接続先へ到達できるかを調べる、手動起動の初期診断アプリ。登録・WebSocket・WebRTC・音声・CI-V 書き込み・PTT・送信は実装しない。公式ファームウェアや改変 DAT は含まない。

## 状態

- ICAP SDK v1rc / ABI 3、commit `a955722109900952f11ebec508f15b1052498057` に固定。
- 日本版 IC-705、SQ6EMM `20261204v17 TEST`（Icom 1.41）を調査上の候補とする。日本版での当該リリースの実機検証は上流でも未確認。導入推奨を意味しない。
- ホスト側通信ロジックの16ケース試験は合格。ARM GNUビルド、APPパック、ICAPアダプター実コンパイル、実機起動、実サーバー接続は未実施。書き込み可能なAPPは未生成。
- SDKのTLSは証明書を検証しない。実認証情報・トークン・個人情報は送らない。HTTP応答は到達性の参考であって真正性や登録成功の証明ではない。

## 構成

- `src/main.c`: ICAP APIアダプター、メモリ診断、WLAN状態、SDログ。
- `src/probe.c`, `src/probe.h`: 接続・HTTPステータス解析（依存注入、ホスト検証可能）。
- `tests/test_probe.c`, `test.sh`: ホスト試験。
- `build.sh`: 上流SDKコミットと指定コンパイラ版を照合し、ARM向けELF/APPを生成するための未実行スクリプト。
- `docs/VALIDATION.md`: 試験内容と判定基準。

## ホスト試験

Linux/WSLで `./test.sh`。実施環境は GCC 14.2.0、UBSan、有効な警告をエラー扱い。

## ARMビルド（未検証）

Linux/WSLに Git、Python 3、Arm GNU Toolchain の安定版を導入する。実機用コンパイラは未選定・未検証のため、使用する正確な版を別途固定する。`ARM_GCC_VERSION` は `arm-none-eabi-gcc -dumpfullversion -dumpversion` の出力と一致させる。

```sh
export ARM_GCC=arm-none-eabi-gcc
export ARM_GCC_VERSION='承認した正確な版番号'
./build.sh
```

ネットアクセス可能な環境で初回に上流SDKを取得する。別途取得した同じコミットを利用する場合は `ICAP_SDK_DIR` にパスを指定する。ビルド成功後に `build/WTRXPROB.APP` が作られる想定。実機検証前にバイナリ構造、CRC、スタック、セグメントサイズを確認すること。

## 実機試験の条件

まずバックアップ・復旧経路を確認し、上流の対象地域・FW・SDランタイムを一致させる。既存実機への導入は別途判断する。無線送信は実施せず、PTTを操作しない。APP生成と検査が完了し、適合するICAPがすでに動作する検証機に限り、`IC-705/Apps/WTRXPROB.APP` を置いて Apps メニューから手動起動する。AUTORUNは設定しない。

画面と `IC-705/Apps/WTRXPROB.LOG` に診断値を16進数で表示・保存する。ログは毎回上書き。WLAN=0 はIP接続状態。TLS OPEN=1 はソケットが開いたこと、HTTP=0 は有効なHTTPステータス未取得、RESULT=0 はステータス解析成功（認証・WebSocket成功ではない）。例: 0x00000191=401、0x000001AA=426。エラーは32ビット2の補数表現。STOPで終了する。

## 参照元

- https://github.com/sq6emm/icap-sdk/tree/a955722109900952f11ebec508f15b1052498057
- https://github.com/sq6emm/icom-custom-firmware
- https://github.com/T-labDevelopment/WebTRX-Lanadapter （管理接続URLの確認）

上流SDKは別途取得し、そのライセンスに従う。このリポジトリは上流のコードやIcomバイナリを再配布しない。
