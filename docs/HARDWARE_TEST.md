# 実機試験票 — Phase 1 / v0.1.0-probe

状態: 未実施。純正FWの変更は本試験に含めない。送信・登録・遠隔制御なし。
対象は対応する ICAP ABI 3 と同じ版の SD runtime が正常動作している IC-705 に限る。日本版 20261204v17 TEST の上流実機検証状況、復旧方法、技術基準適合・変更手続き等を確認するまで、新規導入は行わない。純正機ではAPPを実行できない。

## 準備

1. 純正・既存カスタムFWの版、地域、SD runtime版を控える。
2. SDカードの内容をPCにバックアップする。既存設定と個体固有のバックアップは公開Gitに登録しない。安定した電源を使用し、無線送信を行わない。
3. [Build #4の成果物](https://github.com/T-labDevelopment/IC-705_WebTRX_CFW/actions/runs/49955794907/artifacts/17070429163) を取得して展開。ファイル名 WTRXPROB.APP、3040 B。
4. Windows PowerShellで `Get-FileHash .\WTRXPROB.APP -Algorithm SHA256` を実行。期待値は `2fbfcb77c445a4168d95be6072e542d5b64504cba7f412ade0d574ca0aa9528d`。不一致なら使用しない。
5. HELLO等の既存ICAPアプリが手動起動・STOPできることを先に確認する。
6. 無線機を停止した状態で `IC-705/Apps/WTRXPROB.APP` を追加。既存ランタイムは置換せず、AUTORUN設定は変更しない。

## 試験項目

| ID | 条件 | 判定 | 記録 |
|---|---|---|---|
| H01 | WLAN未接続、AppsからWTRXPROBを手動起動 | 画面表示、WLANエラー、通信なし、STOPで復帰 | 未実施 |
| H02 | WLANステーションモード、IP取得済み、インターネット接続 | メモリ値取得、TLS OPEN=1、有効HTTPステータス、RESULT=0、close_rc=0、LOG保存 | 未実施 |
| H03 | H02の診断結果が表示された状態でSTOP | 通常無線機画面に戻る、フリーズなし | 未実施 |
| H04 | 手動再起動でH02を再試行 | 同じ手順が再現しログ更新、前回ログは先に退避 | 未実施 |
| H05 | 接続処理中のSTOP | 停止可能、通常画面へ復帰。STOP前のログ保存は保証されない | 未実施 |

H01→H05を実施。各試験で意図しない送信がないことを確認し、異常時は以後の試験を中止。接続タイムアウト5秒に対するSTOPの応答は未検証。
H02のHTTP 401/403/426等は無認証HTTP応答として有効。TLSの相手証明書は検証されないため、WebTRXの真正性・WebSocket・登録成功を意味しない。

## ログ回収

`IC-705/Apps/WTRXPROB.LOG` は毎回上書きするので、実行ごとにPCへコピー。SDを取り外す前に無線機を停止する。
記録項目: fw_build, mem_rc, free_bytes, heap_bytes, wlan_rc, tls_open, http_status, result, close_rc, elapsed_ms。全値は16進表記。
エラーは32bit符号付き値として解釈。例: FFFFFFF7=-9 (WLAN未接続), FFFFFFF6=-10 (DNS), FFFFFFF5=-11 (接続/TLS), FFFFFFF4=-12 (タイムアウト)。
結果が無い場合は画面写真、FW/SD runtime版、停止・復帰の状況を残す。WLANパスワードや認証情報、個体固有のバックアップを公開しない。

## 次フェーズへの移行条件

H01〜H05の結果取得、実際の空きRAMとヒープを確認。正常なHTTP応答があっても証明書検証が解決するまで実認証情報を送らない。
