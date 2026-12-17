# 全ストレージバックアップ関連Git調査 (2026-12-17)

ユーザー指示により、J140原状回復方針の補助資料を調査。読み取り専用。実機操作・CFW生成・第三者コードの取り込みなし。

## 最有力参考
Curium-3391/ic705-backup-firmware, main 3c4e64e5f47f76b7ee796b3c76eb756376ef8a07, release v1.0.0 (2026-11-26)。リリースの添付assetなし。純正DAT、実機dumpを配布しない。
https://github.com/Curium-3391/ic705-backup-firmware
https://curium-3391.github.io/ic705-backup-firmware/
- J140 RB3-B5のみ単一JP個体でG1-G7実機検証済みとの上流報告。J141/E140/E141は候補、issue #9 open (2026-12-16更新)、実機未認定。
- J140入力DAT SHA256 2522f62211ad5fdb313e793f94bb0574a22327660bdbde47ba9124f424114e45 は提供済み基準と一致。
- 上流はMAINの4B分岐変更+13,660B追加、純正64KiB bootstrap/loader、DSP/FPGA、WLANイメージ維持を報告。出力705RB3B5.dat SHA256 17841ee947ad2a20912b289770776817963d73cfcf9d6b16b76cd8c32fc903bb。
- 全5チップ: IC704 16MiB, IC705/706 各128KiB, WLAN 4MiB, IC553 2MiB。合計22.25MiB。2回読み出しとSHA256、SD保存、一回限りトリガー、TX抑止、SD同期/アンマウント、再起動確認。
- 上流のstorage_write_operations=0はバックアップ処理中の記録であり、初回CFWインストールは書換えを伴う。MAIN dumpは導入後。WLAN等は純正動作に伴い変化し得る。完全な工場出荷時イメージ・全チップの非分解書戻しは未実証。
- G6: 純正SDアップデータで705J140.datへ復帰。純正複数スロットの同一内容による切替不成立の可能性を記載。起動不能時に自動ロールバックを保証しない。
- 関連開発資料: firmware/README.md, rb3_backup_symbols.ld, rb3_target.h, rb3_backup_j140_hal.c, tools/verify_b5_backup.py, docs_technical/HARDWARE_VERIFICATION_STATUS.md, TROUBLESHOOTING_AND_RECOVERY.md。SDアクセス、純正関数呼び出し、RAM割当、ARM/Thumb連携、最小追加コードの設計参考。既存機能への接続点を無条件で流用しない。上流再現ビルドはArm GNU 14.3.Rel1、本企画14.2.1とは別管理。G1-G7の実測は本企画の試験結果ではない。
https://github.com/Curium-3391/ic705-backup-firmware/issues/9

## 他の参考
sq6emm/ic705-ic9700-ic905-bring-your-own-firmware commit a91231f64e8afbe34353994786e8276a3b54f1a9, IC705_FLASH_LAYOUT.md, IC705_DAT_FORMAT.md。フラッシュ配置・DAT形式の参考。外部プログラマと部品取り外しを伴う読み書きは物理改造禁止条件に反するため不採用。
https://github.com/sq6emm/ic705-ic9700-ic905-bring-your-own-firmware
sq6emm/icom-custom-firmware: A/Bブートローダー改変を含む上流版は復旧方針不適合。バックアップパッケージではない。
BI1BIF/IC-705-Firmware: J140/E140追加機能CFW。全ストレージバックアップの実績として扱わない。
調査した公開Gitに、所有個体の完全未改変全チップイメージを非分解で復元する検証済み配布パッケージは確認できず。

## 本企画の扱い
J140 DAT再適用による原状回復を本線とし、RB3-B5を任意のバックアップ候補・最小差分実装の参考とする。ユーザーの導入指示なしに書換えを実施しない。既存R01-R07ゲートは未通過。個体ダンプ・認証情報は公開Gitに登録しない。
