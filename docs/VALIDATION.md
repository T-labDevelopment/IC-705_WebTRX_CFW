# Validation record — 2026-12-17

## 実施済み

`./test.sh` GCC 14.2.0 / C11 / -Wall -Wextra -Werror -pedantic / UBSan

16ケース: HTTP 401・426・200、形式不正、範囲外コード、数字以外のコード、接続失敗、送信タイムアウト、送信0バイト、送信中STOP、受信期限超過、早期切断、受信エラー、close失敗、開始前STOP、過長応答。分割送信・分割受信、ソケット解放、無認証リクエスト内容も検査。

結果: PASS。最初の試験では長大応答のモックが全断片に250msを加算し期限切れとなったため、即時データ受信とタイムアウトを区別するモックに修正して再試験した。

`sh -n build.sh test.sh`: PASS。

## 未実施・ブロッカー

当初のローカル環境ではARM GNU Toolchainおよび外部DNSの制約があったが、GitHub Actionsによる実コンパイルで解消済み。実ファーム・エミュレーター・実機・実WebTRX通信の検証なし。接続APIのSTOP中断はSDK文書上の説明に依存し、5秒の接続タイムアウトと500ms STOPポーリング規則の両立は実機で確認が必要。

## 次の実測

1. 【完了】SDK固定コミットとARM GCC安定版によるビルド・APP検査。結果は下記。
2. 日本版ICAP実機でHELLO.APPを先に確認。バックアップ、復旧方法、無線送信に関する適法性を確認。
3. WTRXPROBを手動で実行し、空きRAM・ヒープ、WLAN接続、TLSソケット、HTTPステータス、時間、close結果を確認。
4. WLANなし・接続断・STOPを検証。通信失敗で通常無線機UIが固まらないことを確認。
5. WebSocketや登録へ進む前にサーバー証明書検証が可能な仕組みを設計する。登録秘密を検証なしTLSで送らない。

## 判定

HTTP 401/403/426などの受信でもHTTPレベルの応答確認になる。TLS証明書未検証のため相手の真正性は不明。登録・WebSocket・WebRTCは未達。接続失敗時にはWLAN状態、DNS、TLS、接続期限のどこが問題か分けて検証する。

## ARM CI実績

- [Build #4](https://github.com/T-labDevelopment/IC-705_WebTRX_CFW/actions/runs/49955794907): success、commit `caa7670a0d3e9e4c4a35cfa4915a25fe227b1c3e`。
- GCC 14.2.1 / Debian package 15:14.2.rel1-1、binutils 2.44-3+23+b1、Python 3.13.5。
- Host 16/16、synthetic APP validator 13/13、ARMリンク、パック、独立検査、未解決シンボル検査すべて成功。
- APP 3040 B、image 2800 B、BSS 8 B、stack宣言4096 B、relocations 44、CRC32 46ee4eb8。
- APP SHA256: `2fbfcb77c445a4168d95be6072e542d5b64504cba7f412ade0d574ca0aa9528d`。
- [成果物](https://github.com/T-labDevelopment/IC-705_WebTRX_CFW/actions/runs/49955794907/artifacts/17070429163) の保存期限は2027-01-16 UTC。
- 実機試験の結果は未取得。手順は [HARDWARE_TEST.md](HARDWARE_TEST.md)。
