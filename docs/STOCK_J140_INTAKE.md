# 日本版純正FW 1.40 受領・読み取り専用調査 (2026-12-17)

ユーザー提供の 705J140.zip をローカルで読み取り、ZIP内の唯一のDATをメモリ内で検査。実機操作、DATの変更、書込み用出力、原本や展開バイナリのGit登録は行っていない。

|対象|容量 B|MD5|SHA-256|
|---|---:|---|---|
|705J140.zip|8,534,581|未記録|0bd11ab2dc9c9dbf38840dadcc825b0c0a030b7eacb4f050fc585e386f9fa833|
|705J140.dat|12,259,086|b605171288db4a74e0992a8f2afcb1c3|2522f62211ad5fdb313e793f94bb0574a22327660bdbde47ba9124f424114e45|
|展開MAIN CPU|3,558,076|c8202dfae07bca21b2d28f6015346863|d25971deae61ab0db52ed80338516119367887728da6e67a29d05710aceac4a9|
|展開bootstrap|65,536|9f97d0004c205a5d5bb247578098e153|8c55e7f49477985f994e79d83b111048ace533bfacce70a62ef80a6543d732db|

DATの容量/MD5/SHA256とMAINの容量/MD5/SHA256は Curium-3391/ic705-backup-firmware commit 3c4e64e5f47f76b7ee796b3c76eb756376ef8a07 の docs/patches/705J140_rb3_b5.json input に完全一致。第三者基準との一致でありメーカー署名検証ではない。
https://github.com/Curium-3391/ic705-backup-firmware/blob/3c4e64e5f47f76b7ee796b3c76eb756376ef8a07/docs/patches/705J140_rb3_b5.json

## コンテナ実測
上流の公開形式説明（sq6emm/icom-custom-firmware commit 1c954fca97da861c015561cf878a70a260610f60, icom_rza1_decode.py, ic_rza1_repack.py）に基づき、ローカルの読み取り専用処理で確認。MD5領域はファイルオフセット [0x64,0x9c0064)、直後の16Bダイジェストに一致。展開bootstrap 64KiBとMAINのARMベクタを確認。MAINストリームは展開領域オフセット0x10008、ヘッダーの圧縮長2,071,676 B、実消費2,071,674 B、展開長3,558,076 B。ダイジェスト以降2,035,354 Bのデータは未分類。実機の書き込み領域や更新時の条件分岐は未特定。
https://github.com/sq6emm/icom-custom-firmware/tree/1c954fca97da861c015561cf878a70a260610f60

## 判定
- 旧FWイメージを入力せずMAINイメージを独立展開し第三者基準ハッシュに一致したため、MAINは単純な旧版依存差分ではない。
- DAT全体が全チップの生イメージかどうかは別問題。公式更新用コンテナであり、16MiB MAIN flash、2MiB DSP/FPGA flash、4MiB WLAN flash、128KiB×2 EEPROMの全ストレージ22.25MiB（第三者資料）をそのまま格納した全チップ生バックアップではない。圧縮の存在から容量比較だけで収録範囲は断定しない。
- 個体校正・設定・製造情報を復元できる保証なし。公式設定バックアップと純正更新DATは別。
- 上流のJ140バックアップCFWは純正bootstrap維持・J140への復帰実機実績を報告しているが、バックアップ用CFWを先に導入する必要があり、MAINダンプは導入後。未改変時の全フラッシュ正本や非分解での完全復元を保証しない。本企画では未導入。
- J140 bootstrap MD5は上流J141パッチが宣言する入力bootstrap MD5とも一致。J141実ファイル自体は未取得。MAINのアドレスや差分を版間で流用しない。
- 日本版1.40は2025-08-21の公式版、最新1.41は2026-12-04。J140を追加のオフライン解析対象として記録し、既存J141対象の監査ツールやSDK固定条件を変更しない。最終採用FWは未決定。

公式: https://www.icom.co.jp/support/drivers/8603/ / https://www.icom.co.jp/support/drivers/9157/
復旧参考: https://github.com/Curium-3391/ic705-backup-firmware/tree/3c4e64e5f47f76b7ee796b3c76eb756376ef8a07
原状回復ゲートは未通過。物理改造禁止、純正boot維持、実機導入保留を継続。公式利用条件を尊重し、純正ファイル・抽出コード・改変DATは公開Gitに含めない。

## 後続決定
ユーザーは純正J140 DATの再適用による原状回復を許容。J140を先行解析・復帰検証基準とする。詳細は RECOVERY_POLICY.md Rev.2。最終リリース対象の確定および実機導入は未実施。
