# ARM build gate — 2026-12-17

基準: v0.1.0-probe (842ac1d)。アプリ機能は変更しない。
Debian 13 stable の gcc-arm-none-eabi 15:14.2.rel1-1 を選定。上流SDKは既存 build.sh のコミットに固定。
参照 https://packages.debian.org/trixie/gcc-arm-none-eabi

GitHub Actions の ICAP ARM probe build はホスト試験、ARMクロスビルド、ICAP公式パッカー、独立ヘッダー/CRC/relocation 検査、未解決シンボル検査を実行する。
合格した場合のみ APP、ELF、検査JSON、ビルド情報、SHA256 を Actions artifact に格納。Release や無線機への書き込みは行わない。

80 KiBのimage+BSS予算はQ65の既存割り当て例から取った保守的な暫定値であり、実機メモリ保証ではない。
スタック4096は宣言値の検査であり、最悪時使用量の実測ではない。
TLS証明書未検証のため認証情報送信禁止。送信/PTT/CI-V変更機能なし。
CI登録だけでARMビルド成功とはしない。Actions実行結果を別途確認すること。

2026-12-17: Build #4 全工程成功。詳細は VALIDATION.md。実機試験は未実施。
