# WebTRX既存サービス互換性基準 Rev.2 — 2026-12-17

## 確定要求
開発対象はIC-705本体単独で運用するCFWであり、外部PC、ESP32、Android端末を製品構成に含めない。現在運用されているP2P接続と同等の通信仕様・外部動作を目標とする。提供PC版バイナリは現行接続方式の参考資料であり、移植対象や全機能の正本ではない。ESP32版とAndroid版の既存開発Gitを実装参考資料とする。SFUは対象外。管理サーバー、既存クライアントにCFW専用の変更を要求しない。IC-705側は外部から既存WebTRX無線機接続サービスと同様に扱えること。独自プロトコル、独自登録方式、新規ポートや独自中継サービスへの置換は採用しない。
純正機能維持、内部SET追加、常駐動作、本体ロック解除による操作権割り込み時も通信維持という従来要求を継続する。

## 参考バイナリ（ユーザー提供、再配布しない）
- webtrxServer-linux-arm64(2).zip SHA256 e4703a323cdaae71bea63059d00cbffac779479a338ea5c580c94c291f7d43a0
- webtrxServer 23,071,224 B / SHA256 e79c9f8315028321957f442263204abca4c0c1c44a94db732b4fa7da4bdcff24
- ELF64 AArch64 GNU/Linux, dynamic interpreter /lib/ld-linux-aarch64.so.1, NEEDED libopus.so.0/libc.so.6, RUNPATH $ORIGIN.
- Go build info: github.com/fumitti/webtrx v1.4.2-0.20261216143233-62dda949568a; main.version=v1.4.2; Go 1.26.3; vcs.revision 62dda949568a2082782fd49b5432ff47c21c116d; vcs.time 2026-12-16T14:32:33Z; vcs.modified=false.
- gorilla/websocket v1.5.1, pion/webrtc/v4 v4.2.13, ice/v4 v4.2.5, dtls/v3 v3.1.2, sctp v1.10.0, srtp/v3 v3.0.10, turn/v5 v5.0.4, datachannel v1.6.0.
- libopus.so.0.8.0 はAArch64 ELF、SONAME libopus.so.0、内部バージョン文字列 libopus 1.3.1。LICENSE.txt同梱。
- 静的解析のみ（file/readelf/go version -m/nm/バイト列検索）。実行、ネットワーク接続、認証、RF制御なし。元ソースの該当コミットはGitHub APIで404、未取得。公開/非公開等の理由は不明。

## 互換性項目と根拠
| 層 | 提供バイナリで確認した根拠 | 実装・検証要求 |
|---|---|---|
| 登録 | /register/start, /register/poll, registerDeviceAndSave | 既存登録/承認/永続化を再現 |
| 管理 | wss://webtrx.live/signal, sendHello, sendEnvelope, sendRadioHealth | TLS検証、既存hello/health/再接続 |
| セッション | session.start/end, handleOffer/acceptOffer/handleICE/handleSessionClientGone | SDP/ICE/セッション終了・再接続 |
| メディア経路 | cloudflare_sfu, startStationPublisher, activeSFUPublisherSession, startRealtimeSession | SFU関連シンボルの存在のみ記録。CFWの実装・合格条件から除外 |
| DataChannel | control-up, control-down, state-down | ラベル/方向/メッセージ型/順序を現行に一致 |
| 操作権 | controlLeaseCoordinator, requestLease, ensureAccess, client:hello, client:permissions, control:status | 既存の役割・リース・権限を維持 |
| 音声 | audio:config, audio:status, Opus/PCM16/G711の型情報 | 現行ネゴシエーションと音声品質/双方向性を比較 |
| 無線機 | radio:status/frequency/mode/ptt/spectrum-meta, spectrum:subscribe | 状態・設定・スコープ・PTTの互換性 |
| その他 | cwRadio, pttCoordinator, radio health, audio settings等のシンボル | IC-705が現行公開する機能範囲を確認して再現 |

文字列・シンボルの存在は実装の存在を示唆するが、動作条件、既定設定、正確なJSONスキーマ、実際に利用される経路の証明ではない。見つからない文字列も非対応の証拠ではない。

## LANアダプターとの照合
参照 T-labDevelopment/WebTRX-Lanadapter commit d4c4f460a03da665d28daef5589ff56218a7974e, firmware/Icom_LAN_Adapter_P4_standalone/components/webtrx_peer/。
- webtrx_management_client.c, webtrx_registration.c: 同じ管理URL、登録start/pollを使用する参考実装。
- webtrx_management.c: session.start/end, webrtc.offer/ice, server.configを解析。
- webtrx_session.c: session.startでtransportがp2p以外なら破棄する現行実装。今回のP2P限定方針と一致する。
- webtrx_radio.c: PCM48k/mono/16bit/20ms、Opus track、state/controlチャネル、client:permissions、control:status、radio:ptt等。現行PC版の正確な対応範囲は未確認。
- LANアダプターとAndroid版のP2P実装を参考に、現行運用の通信仕様を照合する。既存リポジトリは変更しない。参照元は [組み込み参考資料](EMBEDDED_REFERENCES.md)。

## 内部統合の境界
Linux ARM64バイナリはCortex-A9 ARM32/RTXでは直接実行不可。microSDは格納領域でありOS/ISA/RAM差を解消しない。
IC-705 CFW側に互換通信層を独立実装し、外部接続機器で使うUSB/OS依存の無線機I/Oを純正内部CI-V/音声/スコープ制御に置換する。Pion/Go等を同一バージョンで移植すること自体は要求しない。ワイヤ互換性、状態遷移、機能、セキュリティを一致させる。現行P2P運用との相互接続を実測してから互換判定する。
本体割り込み中はセッションを切断せず、既存の権限/制御状態通知を利用できるか検証し、遠隔書き込み/PTTを停止し、受信・監視は可能な限り継続。既存クライアントが理解できない独自メッセージや再接続に依存しない。復帰時は最新状態を同期し、古い操作を再実行しない。内部epochは既存ワイヤ仕様に勝手に追加しない。
TLS証明書検証未対応のICAP APIで実トークンを送らない。セキュリティや送信保護の省略によって互換性を成立させない。

## 比較試験計画（未実施）
1. 提供バイナリを対応Linux ARM64 PCで既存運用条件のまま使用し、許可されたテストアカウント・無線機で登録、管理接続、SDP/ICE、経路選択、データチャネル、音声形式、操作権、再接続を記録。認証情報・トークン・通信内容の秘密は公開Gitに含めない。初期試験は送信なし。
2. 機密情報を除いたプロトコルテストベクトルを作成。P2P、権限、リース、各対応機能とエラー応答を比較。
3. IC-705側互換層をローカル模擬サーバーで検証し、TLS検証を成立させてから実管理サーバーへ接続。
4. 同じ既存クライアントでPC版とCFW版の挙動を比較。対象P2P機能が未実装なら部分互換と明記する。SFUは対象外であり合否に含めない。
5. 本体ロック解除中に同一セッションID/通信を維持し、既存クライアントの操作停止と受信監視、再許可時の状態同期を確認。

今回は静的調査・仕様更新のみ。提供バイナリ、診断APP、実機FW、管理サーバー、既存LANアダプターは未変更。互換性は未検証。

## P2P設計境界
管理WebSocketと既存ICE/STUN/TURNを利用するWebRTC P2Pを対象とする。TURNリレーはWebRTCのP2P接続経路であり、SFUとは区別する。TURNを実際に使用する条件は既存設定・実測に従う。非P2P要求は既存プロトコルに沿って安全に非対応と扱い、純正運用を妨げない。独自SFUや中継基盤を新設しない。

