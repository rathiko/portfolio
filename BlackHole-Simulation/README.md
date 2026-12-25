# BlackHole-Simulation（ブラックホール重力レンズシミュレーション）

卒業研究「ブラックホール近傍の物理現象とゲームへの応用」の一部として作成した、標準C++のシミュレーションです。
一般相対性理論にもとづいてブラックホール周辺の光の軌道を数値計算し、見え方を画像・アニメーションとして出力します。

| 弱い重力場の近似 | 強い重力場のレイトレーシング |
|---|---|
| 〔`![弱い重力場](https://github.com/rathiko/portfolio/tree/main/BlackHole-Simulation/01_WeakField/BHGravityLens)〕 | 〔`![強い重力場](https://github.com/rathiko/portfolio/tree/main/BlackHole-Simulation/02_StrongField/Gravitational-Lensing)〕 |

- **出力アニメーション**：〔https://drive.google.com/file/d/1-Q2DcXGXBmXAeN7KJvMTcXqmUL-1ftp3/view?usp=sharing〕
- **説明資料**：[Docs/〔解説資料_ブラックホール_重力レンズシミュレーション〕.pdf]([Portfolio_README\BlackHole-Simulation\Docs\解説資料_ブラックホール_重力レンズシミュレーション.pdf] | (https://github.com/rathiko/portfolio/blob/main/BlackHole-Simulation/Docs/%E8%A7%A3%E8%AA%AC%E8%B3%87%E6%96%99_%E3%83%96%E3%83%A9%E3%83%83%E3%82%AF%E3%83%9B%E3%83%BC%E3%83%AB_%E9%87%8D%E5%8A%9B%E3%83%AC%E3%83%B3%E3%82%BA%E3%82%B7%E3%83%9F%E3%83%A5%E3%83%AC%E3%83%BC%E3%82%B7%E3%83%A7%E3%83%B3.pdf)

## 概要

| 項目 | 内容 |
|---|---|
| 制作期間 | 2026年11月（約1か月）※卒業研究の一部 |
| 制作形態 | 個人制作 |
| 言語 | 標準C++（エンジンは不使用） |
| 開発環境 | Visual Studio Community 2022 |
| 動作確認 | Windows 11 |
| ライブラリ | stb_image.h / stb_image_write.h（画像の読み書き）。それ以外はC++標準ライブラリのみ |

## フォルダ構成

| フォルダ | 内容 |
|---|---|
| [01_WeakField](https://github.com/rathiko/portfolio/tree/main/BlackHole-Simulation/01_WeakField/BHGravityLens) | 弱い重力場の近似（点質量のレンズ方程式）による画像変換 |
| [02_StrongField](https://github.com/rathiko/portfolio/tree/main/BlackHole-Simulation/02_StrongField/Gravitational-Lensing) | 光の軌道方程式をRK4で積分するレイトレーシング（降着円盤・赤方偏移・アニメーション） |

## 見てほしいコード

[02_StrongField/〔メインのファイル名〕.cpp](https://github.com/rathiko/portfolio/blob/main/BlackHole-Simulation/02_StrongField/Gravitational-Lensing/Gravitational-Lensing.cpp)
- **traceRay**：RK4による光の軌道計算と、事象の地平面・降着円盤・遠方への脱出の判定。ブラックホールに近いほどステップ幅を細かくしています（`h = h0 / (1 + 6u²)`）。
- **円盤との交差判定**：1ステップの前後で円盤面の上下が入れ替わったとき、線形補間で交差位置を求めています。
- **降着円盤の色**：標準降着円盤モデルの温度分布、重力赤方偏移とドップラー効果を一つの赤方偏移因子 g で表し、観測温度から色と明るさを計算しています。
- **アニメーション**：光線の判定結果を保存し、各フレームでは色付けのみを行う構造。
- **Vec3 構造体**：ベクトル演算（内積・外積・正規化など）を自作。

```
光の軌道方程式（ビネ方程式、u = 1/r）：u'' = −u + (3/2) r_s u²
```

## 苦労した点

### 1. 弱い重力場から強い重力場への作り直し
最初に弱い重力場の近似（点質量のレンズ方程式）で画像変換を作りましたが、中心付近では近似が成り立たず、正しく描けないことが分かりました。
そこで、光の軌道の方程式（ビネ方程式）をルンゲ＝クッタ法で数値積分するレイトレーシングに作り直しました。

### 2. 3次元の光線を1つの平面に落とし込む計算
光がブラックホールの中心を含む平面内を進む性質を使い、カメラの位置と光線の向きから軌道面と初期条件を求める部分の理解と実装に苦労しました。

### 3. アニメーションの処理時間
フレームごとにすべての光線を計算すると時間がかかりすぎたため、時間で変化しない光の軌道を最初に一度だけ計算して保存し、各フレームでは色付けのみを行う形にしました。

## 参考にした資料

| 対象 | 参考元 | 参考にした部分 |
|---|---|---|
| 01_WeakField | [ShaunFell/Gravitational-Lensing-Visualization](https://github.com/ShaunFell/Gravitational-Lensing-Visualization) | 点質量のレンズ方程式による画像変換の考え方。PythonからC++へ移植・拡張 |
| 02_StrongField | [YIHnb/schwarzschild-ray-tracer](https://github.com/YIHnb/schwarzschild-ray-tracer) | 光の軌道面と初期条件の求め方、ビネ方程式の数値積分、円盤との交差判定の考え方。C++へ移植し、温度による色・赤方偏移・アニメーションを追加 |
| [BlackbodyColor.h](https://github.com/rathiko/portfolio/blob/main/BlackHole-Simulation/02_StrongField/Gravitational-Lensing/BlackbodyColor.h) | Tanner Helland 氏の黒体放射色の近似式 | 温度からRGBへの変換 |
| stb_image.h / stb_image_write.h | Sean Barrett 氏の stb ライブラリ | そのまま使用 |

## 生成AIの使用について

- **ソースコード**
  - 強い重力場のレイトレーシング、降着円盤の色、重力赤方偏移・ドップラー効果、アニメーションの実装：AIから実装の手順や式のヒントを多く受けながら自分で記述し、出力結果を確認しながら修正しました。
  - 弱い重力場：PythonからC++への移植で、書き方の確認にAIを利用しました。
  - エラーの原因調査やコードレビューにAIを利用しました。
- **資料**：説明資料および本READMEの文章の構成・推敲にAIを利用し、内容は自分で確認・修正しました。
- **アセット（背景画像）**：NASA SVS「Deep Star Maps 2020」を使用しており、生成AIは使用していません。
