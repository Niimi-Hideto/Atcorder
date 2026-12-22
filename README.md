# AtCoder

C++でAtCoderの過去問（ABC300以降）と『競技プログラミングの鉄則』を解いている精進リポジトリです。

<!-- ATCODER-STATS:START -->
<a href="https://atcoder.jp/users/nim16">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="stats/card-dark.svg">
  <img alt="AtCoder nim16 のレート" src="stats/card-light.svg" width="100%">
</picture>
</a>

## レート推移

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="stats/rating-dark.svg">
  <img alt="AtCoder レート推移" src="stats/rating-light.svg" width="75%">
</picture>
</p>

## 精進

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="stats/cumulative-dark.svg">
  <img alt="初めてACした問題数の累積" src="stats/cumulative-light.svg" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="stats/ac-heatmap-dark.svg">
  <img alt="AtCoder 精進ヒートマップ" src="stats/ac-heatmap-light.svg" width="100%">
</picture>

<sub>GitHub Actions で毎週日曜に自動更新（2026-12-23 更新）。AC数と精進のグラフは [AtCoder Problems](https://kenkoooo.com/atcoder/#/user/nim16) の提出データから集計</sub>
<!-- ATCODER-STATS:END -->

## リポジトリの中身

| 場所 | 内容 |
|---|---|
| [`ABC_A`](ABC_A) ・ [`ABC_B`](ABC_B) ・ [`ABC_C`](ABC_C) ・ [`ABC_D`](ABC_D) ・ [`ABC_E`](ABC_E) | ABCの問題記号ごとの解答 |
| [`ABC_Re_A`](ABC_Re_A) ・ [`ABC_Re_B`](ABC_Re_B) ・ [`ABC_Re_C`](ABC_Re_C) | 解けなかった問題の解き直し・書き直し |
| [`競技プログラミングの鉄則`](競技プログラミングの鉄則) | 鉄則本の問題（章ごとのフォルダ） |
| [`template.cpp`](template.cpp) | 解答のひな形 |
| [`.github`](.github) ・ [`stats`](stats) | このREADMEの自動更新（スクリプトと生成した画像） |

- 言語は C++17。ACしたコードだけを置く
- ファイル名は問題記号＋コンテスト番号（例：`A460.cpp`）。同じ問題の書き直しは `C449_2.cpp` のように末尾に番号を付ける
