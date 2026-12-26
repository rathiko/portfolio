# GalacticMoon（重力シューティング）

惑星やブラックホールの重力を利用して宇宙を飛ぶ3Dシューティングゲームです。
タイトル画面とミニゲームでは、光の軌道を数値計算するブラックホールをリアルタイムに描画しています。

〔ゲーム画面のスクリーンショット：`![ゲーム画面](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Docs/GamePlay_GalacticMoon.png)〕

- **プレイ動画**：〔https://youtu.be/-tN0DdHrkYs%E3%80%95〕
- **説明資料**：[Docs/〔提出作品説明①_GalacticMoon〕.pdf](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Docs/%E6%8F%90%E5%87%BA%E4%BD%9C%E5%93%81%E8%AA%AC%E6%98%8E%E2%91%A0_GalacticMoon.pdf)

## 概要

| 項目 | 内容 |
|---|---|
| 制作期間 | 2025年10月〜2026年12月 |
| 制作形態 | 個人制作（プログラム・ゲームデザイン・UIのイラストを担当） |
| エンジン | Unreal Engine 5.5.4 |
| 開発環境 | Visual Studio Community 2022 |
| 動作確認 | Windows 11 |
| ライブラリ | なし（UE5標準機能のみ。エフェクトは Niagara） |

※3Dモデル・エフェクト・サウンドの一部に外部アセットを使用しています。操作方法と詳しい仕様は、説明資料((https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Docs/%E6%8F%90%E5%87%BA%E4%BD%9C%E5%93%81%E8%AA%AC%E6%98%8E%E2%91%A0_GalacticMoon.pdf)に記載しています。

## 見てほしいコード

| ファイル | 内容 |
|---|---|
| [BHOrbitPlayerComponent](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Source_%E3%82%B2%E3%83%BC%E3%83%A0%E4%BD%9C%E5%93%81%E2%91%A0_GalacticMoon/SpaceShooting/BHOrbitPlayerComponent.cpp) | 固定タイムステップとRK4による軌道計算。加速度を関数（ラムダ）として受け取り、重力モデルと積分処理を分離 |
| [BlackHoleComponent](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Source_%E3%82%B2%E3%83%BC%E3%83%A0%E4%BD%9C%E5%93%81%E2%91%A0_GalacticMoon/SpaceShooting/BlackHoleComponent.cpp) | 相対論的な補正項を含む加速度の計算 |
| [GravityPawnMovement](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Source_%E3%82%B2%E3%83%BC%E3%83%A0%E4%BD%9C%E5%93%81%E2%91%A0_GalacticMoon/SpaceShooting/GravityPawnMovement.cpp) | 標準の移動処理を拡張し、移動計算の前に重力を加える処理 |
| [AsteroidSpawner](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Source_%E3%82%B2%E3%83%BC%E3%83%A0%E4%BD%9C%E5%93%81%E2%91%A0_GalacticMoon/SpaceShooting/AsteroidSpawner.cpp) | Instanced Static Mesh による大量の障害物の配置と、距離に応じた表示の切り替え |
| 敵のコンポーネント群 | Appear / Move / Attack / DistanceCalculation。敵の挙動を役割ごとに分離 |
| [BlackHoleRaytrace.hlsl](https://github.com/rathiko/portfolio/blob/main/GalacticMoon/Source_%E3%82%B2%E3%83%BC%E3%83%A0%E4%BD%9C%E5%93%81%E2%91%A0_GalacticMoon/Shaders/BlackHoleRaytrace_hlsl.txt) | マテリアルのカスタムノード。光の軌道計算、降着円盤の温度による色、重力赤方偏移とドップラー効果 |

## 苦労した点

### 1. 研究で使っていたPythonの軌道計算の移植
Python版は終了時刻までの軌道を一括で計算する構造で、毎フレーム状態が変わるゲームにはそのまま使えませんでした。
現在の位置と速度だけを保持し、1ステップずつ更新する形に作り直しました。
また、フレームレートによって軌道の形が変わる問題が起きたため、経過時間を蓄積して一定間隔で計算を進める**固定タイムステップ**を導入しました。

### 2. 惑星の重力の反映
FloatingPawnMovement に重力を加えると、移動の計算によって重力の効果が打ち消されてしまいました。
処理の流れを調べ、親クラスの移動計算より前に速度へ重力を加える形で移動コンポーネントを拡張して解決しました。

### 3. ブラックホールの描画
光の軌道の微分方程式をルンゲ＝クッタ法で解く処理を、マテリアルのカスタムノード（HLSL）に移植しました。
GPUで毎フレーム計算するため、処理の重さとの両立に苦労しました。遠方の画素では計算を早めに打ち切るなどの工夫をしています。

## 参考にした資料

- **BHOrbitPlayerComponent / BlackHoleComponent**：研究で使用していたPythonの軌道計算コード（〔出典〕）の計算式と考え方を参考に、C++で一から書き直しました。
- **ブラックホールのマテリアル（HLSL）**：[BlackHole-Simulation](https://github.com/rathiko/portfolio/tree/main/BlackHole-Simulation)（自作のC++コード）を移植したものです。参考元はそちらの README に記載しています。
- **温度からRGBへの変換**：Tanner Helland 氏が公開している黒体放射色の近似式を使用しています。

## 生成AIの使用について

- **ソースコード**
  - BHOrbitPlayerComponent：Pythonからの移植にあたり、リアルタイム処理に合う構造や書き方をAIに相談し、自分で実装に反映しました。
  - Unreal Engine 特有の書き方（UPROPERTY / UFUNCTION の指定子、FVector や TArray などの型）を、実装前にAIで確認しました。
  - ブラックホールのマテリアル（HLSL）：AIのヒントを参考にしながら自分で記述し、動作を確認しながら修正しました。
  - エラーの原因調査やコードレビューにAIを利用しました。
- **資料**：説明資料および本READMEの文章の構成・推敲にAIを利用し、内容は自分で確認・修正しました。
- **アセット**：生成AIで作成したアセットは使用していません。
