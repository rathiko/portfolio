# ポートフォリオ（〔平野 航成〕）

〔東海大学 理学部 物理学科 4年〕
物理学を学びながら、C++による数値計算・物理シミュレーションと、Unreal Engine 5でのゲーム制作に取り組んでいます。
「物理的に正しく、かつ軽く動く」ことを大切にしています。

## 作品一覧

| | 作品 | 内容 | 主な技術 |
|---|---|---|---|
| 1 | [BlackHole-Simulation](BlackHole-Simulation/) | 卒業研究。ブラックホール周辺の光の軌道をRK4で数値計算するレイトレーサー | 標準C++ / 数値積分 / 一般相対論 |
| 2 | [GalacticMoon](GalacticMoon/) | 惑星の重力を利用して飛ぶ3Dシューティング。ブラックホールをHLSLでリアルタイム描画 | UE5 / C++ / HLSL |
| 3 | [NewMoon](NewMoon/) | 無重力空間のステルスミニゲーム。衝突・摩擦・回転を力積で計算する物理処理を自作 | UE5 / C++ / 剛体力学 |

各フォルダの README に、開発環境・苦労した点・見てほしいコード・参考にした資料・生成AIの使用箇所をまとめています。

## プレイ動画・実行ファイル

| 作品 | 動画 | 実行ファイル |
|---|---|---|
| GalacticMoon | 〔https://youtu.be/-tN0DdHrkYs〕 | 〔https://drive.google.com/drive/folders/1RI53VWFxiJwLNWhtKlau-v43S_akq0FG?usp=sharing〕 |
| NewMoon | 〔https://youtu.be/T0Gcy8XtByw〕 | 〔https://drive.google.com/drive/folders/1j2-0aBWLp8I_RycE3aiS0VpCdLFu-Bvc?usp=sharing〕 |
| BlackHole-Simulation | 〔https://drive.google.com/file/d/1-Q2DcXGXBmXAeN7KJvMTcXqmUL-1ftp3/view?usp=sharing〕 | ー |

## スキル

- **言語**：C++、HLSL、Blueprint、Python（検証用）
- **数学・物理**：ベクトル・行列、常微分方程式の数値解法（ルンゲ＝クッタ法）、剛体の衝突計算
- **環境**：Unreal Engine 5.5.4、Visual Studio 2022、Git / GitHub

## 生成AIの使用について

設計の相談、エラーの原因調査、コードレビュー、文章の推敲などに生成AIを補助的に使用しています。
物理の式の検証、実装の判断、最終的な確認は自分で行っています。作品ごとの詳しい使用箇所は、各フォルダの README に記載しています。

## 外部アセットについて

Unreal Engine の作品では、3Dモデル・エフェクト・サウンドの一部に外部アセット（Fab など）を使用しています。
ライセンス上の理由から、このリポジトリには外部アセットを含めていません（ソースコードと説明資料のみ公開）。
