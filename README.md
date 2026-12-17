# WebTRX-IC705-Native — v0.1.0-probe

IC-705 内蔵 WLAN から WebTRX 管理接続先へ到達できるかを調べる、手動起動の初期診断アプリ。登録・WebSocket・WebRTC・音声・CI-V 書き込み・PTT・送信は実装しない。公式ファームウェアや改変 DAT は含まない。

## 最終製品の設計方針

WebTRXは純正SETメニューに統合する内部常駐機能とする。外部操作者接続時は自動パネルロック、本体の純正ロック解除操作で割り込み、外部接続は維持する。純正無線機仕様は維持する。詳細は [基本設計 Rev.4](docs/NATIVE_INTEGRATION.md)。現行の診断APPは実装可否を調べるための検証用であり、最終UIではない。IC-705本体単独でWebRTC P2P接続を行い、SFUは対象外とする。PC版は通信仕様の参考、ESP32版・Android版は組み込み設計の参考に限定する。[互換性基準](docs/SERVER_COMPATIBILITY.md) / [組み込み参考資料](docs/EMBEDDED_REFERENCES.md)。

## 最優先制約

物理改造禁止。純正ブートローダー、更新機能、校正・個体データを保護し、筐体を開けずに原状回復できる設計を必須とする。[原状回復・保守方針](docs/RECOVERY_POLICY.md)。SQ6EMMのA/Bブートローダーを含むパッケージの新規実機導入は保留。

純正日本版1.40のDAT再適用による原状回復を許容する。J140を先行解析・復帰検証基準とする（実機導入保留）。

## 状態

- ICAP SDK v1rc / ABI 3、commit `a955722109900952f11ebec508f15b1052498057` に固定。
- 日本版 IC-705、SQ6EMM `20261204v17 TEST`（Icom 1.41）を調査上の候補とする。日本版での当該リリースの実機検証は上流でも未確認。導入推奨を意味しない。
- ホスト試験16件、ARM GNUビルド、APPパック、独立形式検査13件、未解決シンボル検査は合格。実機起動と実サーバー接続は未実施。実機未検証APPは [Actions build #4](https://github.com/T-labDevelopment/IC-705_WebTRX_CFW/actions/runs/49955794907) の成果物。実機試験は [手順書](docs/HARDWARE_TEST.md) に従う。
- SDKのTLSは証明書を検証しない。実認証情報・トークン・個人情報は送らない。HTTP応答は到達性の参考であって真正性や登録成功の証明ではない。

## 構成

- `src/main.c`: ICAP APIアダプター、メモリ診断、WLAN状態、SDログ。
- `src/probe.c`, `src/probe.h`: 接続・HTTPステータス解析（依存注入、ホスト検証可能）。
- `tests/test_probe.c`, `test.sh`: ホスト試験。
- `build.sh`: 上流SDKコミットと指定コンパイラ版を照合し、ARM向けELF/APPを生成するスクリプト。
- `docs/VALIDATION.md`: 試験内容と判定基準。

## ホスト試験

Linux/WSLで `./test.sh`。実施環境は GCC 14.2.0、UBSan、有効な警告をエラー扱い。

## ARMビルド（CI検証済み）

Linux/WSLに Git、Python 3、Arm GNU Toolchain の安定版を導入する。CIで使用した版は Debian 13 の gcc-arm-none-eabi 15:14.2.rel1-1 (GCC 14.2.1)。`ARM_GCC_VERSION` は `arm-none-eabi-gcc -dumpfullversion -dumpversion` の出力と一致させる。

```sh
export ARM_GCC=arm-none-eabi-gcc
export ARM_GCC_VERSION=14.2.1
./build.sh
```

ネットアクセス可能な環境で初回に上流SDKを取得する。別途取得した同じコミットを利用する場合は `ICAP_SDK_DIR` にパスを指定する。ビルド成功後に `build/WTRXPROB.APP` が作られる。CIではバイナリ構造、CRC、スタック宣言値、セグメントサイズを検査済み。

## 実機試験の条件

原状回復ゲート未通過のため新規CFW導入は禁止。まずバックアップ・復旧経路を確認し、上流の対象地域・FW・SDランタイムを一致させる。既存実機への導入は別途判断する。無線送信は実施せず、PTTを操作しない。APP生成と検査が完了し、適合するICAPがすでに動作する検証機に限り、`IC-705/Apps/WTRXPROB.APP` を置いて Apps メニューから手動起動する。AUTORUNは設定しない。

画面と `IC-705/Apps/WTRXPROB.LOG` に診断値を16進数で表示・保存する。ログは毎回上書き。WLAN=0 はIP接続状態。TLS OPEN=1 はソケットが開いたこと、HTTP=0 は有効なHTTPステータス未取得、RESULT=0 はステータス解析成功（認証・WebSocket成功ではない）。例: 0x00000191=401、0x000001AA=426。エラーは32ビット2の補数表現。STOPで終了する。

## 参照元

- https://github.com/sq6emm/icap-sdk/tree/a955722109900952f11ebec508f15b1052498057
- https://github.com/sq6emm/icom-custom-firmware
- https://github.com/T-labDevelopment/WebTRX-Lanadapter （管理接続URLの確認）

上流SDKは別途取得し、そのライセンスに従う。このリポジトリは上流のコードやIcomバイナリを再配布しない。
