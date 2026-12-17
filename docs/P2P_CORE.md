# P2Pセッション基盤 0.1 (2026-12-17)

対象はIC-705本体CFWのみ。PC版は参考、ESP32/AndroidのP2P動作は設計参考。SFU対象外。
本モジュールは独自のC11状態機械で、JSONパーサー・TLS・WebSocket・WebRTC実装ではない。純正処理・診断APPへはまだ接続しない。

## 外部メッセージとの境界
既存外部機器の実装を照合し、認証済み管理接続、セッション開始/終了、offer、ICE、answer、control/state DataChannelの役割を確認。実装は正規化イベントのみを受け取り、外部メッセージ名/JSON構造/権限を勝手に変更しない。transportModeの省略は既存実装に合わせP2Pとして扱う。非P2Pは拒否する。
正式なJSON契約の検証、TLS証明書確認、管理hello.okのID照合、SDP/ICE構文/上限、候補の有界キュー、ICE再交渉、チャネル確立確認は今後アダプターで実装する。現版は先行ICEにDEFERを返すだけで保持しない。再offerは未対応。

## 内部状態
OFFLINE→WAIT→OFFER→NEGOTIATE→CONNECTED→CLOSING→WAIT/OFFLINE。閉鎖失敗・世代番号枯渇はFAULTで新規接続を拒否。管理再接続時も旧peerの閉鎖確認を待つ。単一peerを暫定上限とする（実機RAM・既存複数監視要求は未検証）。ローカル操作権割り込みはセッション終了イベントに変換しない。操作権モデルは別に維持する。monitor()は通信状態のみでPTT許可ではない。

セッションID最大128 ASCII、ローカル世代番号で旧peerコールバックを拒否する。直近終了IDを再開させない。過去全IDの再送/管理WebSocket世代の検証は将来の認証済みアダプターの責務。管理接続ごとの重複・順序保証を未実装のため、このモデル単独でセキュリティを保証しない。入力文字列はNUL終端済み、全呼び出しは直列化する契約。終了処理・タイムアウト・実際のPTT解除は外部アダプターが担当し、別途実装/検証する。

## 試験
C11ホスト10ケース（認証前拒否、P2P限定、ID境界、順序、単一peer、閉鎖待ち、再接続、切断維持、FAULT、世代枯渇）。
ARM向けfreestandingオブジェクトのクロスコンパイルもCIで行う。APPへリンクせず、無線機書込み用バイナリは作成しない。
既存診断APP・Python操作権モデルを維持。GitHub Actionsの結果確認前は試験済みと表記しない。

参照: EMBEDDED_REFERENCES.md / SERVER_COMPATIBILITY.md。非公開参考ソースの複製なし。
