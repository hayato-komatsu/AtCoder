# AtCoder

### 使用教材
> * [AtCoder Problems](https://kenkoooo.com/atcoder/#/table/)
> * [AtCoder Beginners Selection](https://atcoder.jp/contests/abs)
> * [Educational DP Contest / DP まとめコンテスト](https://atcoder.jp/contests/dp?lang=ja)
> * [レッドコーダーが教える、競プロ・AtCoder上達のガイドライン【中級編：目指せ水色コーダー！】](https://qiita.com/e869120/items/eb50fdaece12be418faa#2-3-%E5%88%86%E9%87%8E%E5%88%A5%E5%88%9D%E4%B8%AD%E7%B4%9A%E8%80%85%E3%81%8C%E8%A7%A3%E3%81%8F%E3%81%B9%E3%81%8D%E9%81%8E%E5%8E%BB%E5%95%8F%E7%B2%BE%E9%81%B8-100-%E5%95%8F)
> * [AtCoder での実力アップを目指そう！　～競プロ典型 90 問～](https://qiita.com/e869120/items/1b2a5f0f07fd927e44e9)
> * [競プロ典型 90 問](https://atcoder.jp/contests/typical90)
> * [アルゴ式](https://algo-method.com/)

アルゴ式はアルゴリズムを学ぶのに役に立つ。
問題を見て、どのアルゴリズムを使えばよいかを考察する練習をしたければ、過去問演習が一番良いだろう

### 茶色

<details>
<summary>A, B 問題を解く</summary>

基礎的な内容を学ぶ。
主に
- vector
- set
- map
- 四近傍を配列に持つ
- グリッド
- グラフ
- 全探索

の基礎を理解する。

B 問題は、問題文に書いてある通りに実装するだけでよい問題と、ありうる可能性を全探索して解ける問題がほとんどなので精度を上げていく。
</details>

<details>
<summary>AtCoder Beginners Selection</summary>
初心者典型10問を解く
</details>

<details>
<summary>C 問題を解く(最重要)</summary>
C 問題の AC は茶色に上がるために必要なので、正答率を上げる

- 必要な知識
    - 全探索
    - bit 全探索
    - UnionFind
    - 累積和
    - DFS
    - BFS
    - 二分探索

A 問題がある程度解けるようになったら B 問題へ移行。B 問題もある程度解けるようになったら C 問題に移行する。ABC 212 以降の問題がおすすめ。
</details>

### 緑

<details>
<summary>C問題を全て解く</summary>
C問題を落とすと緑には確実に上がれないので、沢山解いて精度を上げる。
</details>
<details>
<summary>EDPC（DPまとめコンテスト）をやり始める</summary>
DP（動的計画法）の練習
</details>
<details>
<summary>レッドコーダーが教える、競プロ・AtCoder上達のガイドライン【中級編：目指せ水色コーダー！】をやり始める</summary>

</details>

<details>
<summary>A, B 問題を埋める</summary>
自己満足
</details>

### 水
<details>
<summary>レッドコーダーが教える、競プロ・AtCoder上達のガイドライン【中級編：目指せ水色コーダー！】の続きをやる</summary>

</details>
<details>
<summary>競プロ典型 90 問</summary>
典型内容の基礎固めをする。新しい知識・アルゴリズムを習得する。
</details>
<details>
<summary>EDPC（DPまとめコンテスト）の続きをやる</summary>

</details>
<details>
<summary>D, E 問題をひたすら解く</summary>
結局過去問。黄色難易度、青色難易度は現段階では難しすぎるので解かなくてよい。
</details>
        
### 青
### 黄
### 橙
### 赤

### 普段の練習で意識すること

すぐに解説を読むよりも、粘り強く考え続けることが重要
1. 脳の引き出しの練習
    - 手持ちの武器を引っ張り出して当てはめる試行錯誤
    - この過程で、「このアルゴリズムが使えない理由」「似た方法を使える境界線はどこか」が明確になり、知識の脳内ネットワークが強固になる
2. 解説の吸収率が跳ね上がる
    - 試行錯誤した後に解説を見ると、脳への染み込み方が違う
    - 自分がどこで壁にぶつかっていたのかを明確にできる
3. 結局本番につながる
    - 普段の練習で「2,30分考えたら、方法が見えてきて解けた」という成功体験を積むと、本番でも粘り強く思考を続けられる

### markdown 作成時の注意
数式を打つ際は
1. `$...$`の前後に半角スペースを入れる
2. `$$...$$`を使用する際は、
```
空行
$$
...
$$
空行
```
とすること

でないと、githubで上手く表示されない

### atcoder library
- `includePath` の通し方
1. VS Codeで `Ctrl + Shift + P` を押し、`C/C++: Edit Configurations (JSON) `を選択
2. 以下の内容をコピペ
```json
{
    "configurations": [
        {
            "name": "Linux",
            "includePath": [
                "${workspaceFolder}/**"
            ],
            "defines": [],
            "compilerPath": "/mnt/c/opt/cling/cling_2020-11-05_ROOT-ubuntu2004/bin/clang-5.0",
            "cStandard": "c11",
            "cppStandard": "c++17",
            "intelliSenseMode": "linux-clang-x64"
        }
    ],
    "version": 4
}
```