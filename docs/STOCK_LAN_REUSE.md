# 純正LAN/CI-V再利用調査 Rev.1 (2026-12-17)

目的: 純正RF/DSP/FPGA・設定・操作体系を維持し、WebTRXをMAIN CPU内部サービスとして追加する。外付けアダプターを最終構成にしない。

## 確認した公開インターフェース
Icom IC-705 CI-V Reference Guide (2020-07-21版), pp.2–4,6:
https://www.icomeurope.com/wp-content/uploads/2020/08/IC-705_ENG_CI-V_1_20200721.pdf
最新版案内: https://www.icomjapan.com/support/manual/3064/
この表は確認した版の仕様。対象J141実機での挙動は未検証。
| CI-V body (hex) | 意味 | 初期試験 |
|---|---|---|
|03|周波数読出し|可|
|04|モード読出し|可|
|15 02|Sメーター読出し|可|
|16 50|現在のロック状態読出し|可|
|1A 05 00 62|SPEECH/LOCK割当読出し|可|
|1A 05 00 63|ロック種別読出し|可|
|16 50 00 / 01|純正ロック解除/設定|実機試験未実施、将来の比較対象|
|1A 05 00 63 00 / 01|メインダイヤル/パネル種別設定|永続設定の変更を避けるため自動使用しない|

既定アドレス A4、コントローラ E0。読み出し例 FE FE A4 E0 16 50 FD、応答 FE FE E0 A4 16 50 00/01 FD。実機の設定アドレスを尊重。FB/FAはACK/NAKで、状態反映の保証ではない。
純正ロックの読出しと操作体系が公開されている点は前回の内部API調査を補強する。ただしロック解除の発生源、パネル全体に対する一時的なロック、内部イベント、メニュー表示中のCI-V動作は文書だけでは確定できない。単なる状態変化を本体操作と断定せず、内部イベントで識別することを最終目標とする。

## 比較試験 (未実施)
純正FWのまま、USB CI-Vまたは既存LANクライアント経由で読出しを行う。PTT操作・設定書き換えなし。
1. 通常画面でロック状態・種別・キー割当を読み出す。
2. 本体で通常のSPEECH/LOCK操作を行い、読み出しで変化を観測する。ロック解除後もクライアント接続が維持されるか確認。
3. MENU/SET画面、メインダイヤル/パネル両種別、短押し/長押し割当で比較する。設定変更は必要ならユーザーが本体で行い元に戻す。自動書込みなし。
4. 既存LAN受信音声の実測: PCM形式、サンプルレート、パケット間隔、スケルチ挙動、欠落率、CPU負荷を記録。純正設定や他クライアントを強制切断しない。
5. 外部比較の結果を内部アダプター設計に反映。実機での遠隔操作権取得は別途検証。

## 既存WebTRX LANアダプター照合
T-labDevelopment/WebTRX-Lanadapter commit d4c4f460a03da665d28daef5589ff56218a7974e の firmware/Icom_LAN_Adapter_P4_standalone/components を読取。
- civ/include/civ.h: CI-Vフレーム解析/周波数デコードのインターフェース。純粋処理は移植候補。
- radio_control/include/radio_control.h: 周波数、モード、PTT、ACK/NAK/timeoutと制御解放。USB依存部分は内部純正APIに置換が必要。
- icom_lan/icom_lan.c: 50001–50003のRS-BA1互換実験サーバー。PCM48k mono codec 4等を使う。これはアダプター側サーバーで、IC-705純正内部コードでもクライアントでもない。実装そのものを無条件移植しない。
- webtrx_peer/webtrx_radio.c: PCM48k mono 16bit、20msフレームのOpus処理、CI-V/スコープ/DataChannel、PTT解放・keepalive。ESP固有APIは直接移植不可。プロトコル構造を再利用候補とする。
- radio_audio/include/radio_audio.h: RX/TX PCMの抽象境界の参考。USB音声は内蔵AF経路に置換が必要。

公開wfview資料 https://wfview.org/wfview-user-manual/preferences-file/ および https://wfview.org/wfview-user-manual/getting-started/ はIcomネットワーク音声のLPCM mono16bit・複数サンプルレートを記載。IC-705 J141で48kHzが利用可能な内部PCM経路と同時利用性能を保証しない。
実機運用例 https://note.com/mfrep/n/n785b47074c9e は外部wfviewからIC-705を操作した例。内部常駐化の実績ではない。

## 実装候補の優先順位
A. 純正CI-Vディスパッチと純正LANのAF/変調/スコープ生成処理をMAIN CPU内で再利用する（本命・接続点未同定）。純正ネットワークサーバーへの自己接続を必要条件にしない。
B. 純正RS-BA1クライアント相当を内部から使う案は、CC3120の自己IP/loopback可否・ソケット消費・既存セッション競合が未確認のため比較案に留める。
C. 既存ICAP APIは実測用。8kHz RX・制御不足のため最終仕様を満たすと断定しない。

Opus 48kHz mono16bit PCMは96,000 B/s、20msで1,920 B。8kHzなら16,000 B/s、320 B/20ms。これは非圧縮PCM単方向の計算値で、WebRTC帯域やRAM割当の実測ではない。WebRTC RTPのOpusクロックと入力サンプルレートは区別し、現行WebTRX互換を確認する。
セッションと操作権は分離。本体解除時に通信切断・再接続を強制しない。管理接続のみではロックしない。RS-BA1/CI-Vとの排他、ローカルイベントの出所、TLS証明書検証は未解決。

## 次の前提
純正日本版705J141.datの正規取得とハッシュ照合、内部コード解析、実機比較ログが必要。純正データは公開Gitに含めない。今回の成果は調査・設計資料のみで、診断APP・既存WebTRXコード・無線機は未変更。
