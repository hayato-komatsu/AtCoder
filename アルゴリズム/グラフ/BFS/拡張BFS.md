# 拡張BFS

### 概要
- 「場所」だけでなく「場所と様子の組」を1つの頂点と考えて行うBFS（状態拡張BFS）
- 様子の例：鍵を持っているか、壁を壊したか、向き、時刻を $K$ で割った余り
- 計算量：様子の種類を $S$ として $O((V + E) \times S)$

### 使える前提条件
- 場所だけでは、次に動ける所が決まらない
- 様子の種類が少ない（頂点数 $\times S$ が $10^7$ くらいまで）
- 1回の移動の重みが同じ
- 合わない時
    - 様子の種類が多い → 「少ないほど得」な様子（壊した回数など）を距離の方に回せないか考える

### 消せる無駄
- 同じ「場所と様子」に、別の道で何度も来て調べ直している

### アルゴリズム
1. 「次に何ができるか」を決めるのに必要な情報を書き出し、様子とする
2. 距離の配列に、様子の分の次元を足す
3. あとは、ふつうのBFSと同じ。様子が変わる移動は、別の様子の頂点へ進む

| 項目 | ふつうのBFS | 拡張BFS |
| --- | --- | --- |
| 1つの頂点 | 場所 $(r, c)$ | 場所と様子 $(r, c, s)$ |
| 距離の配列 | `dist[r][c]` | `dist[r][c][s]` |
| 見ているグラフ | 元のグラフ | 元のグラフを様子の数だけ重ねた、階層のグラフ |

### 例題
#### 問題
- $H \times W$ の迷路がある。`S` がスタート、`G` がゴール、`.` が通路、`#` が壁
- 1秒で上下左右の隣のマスへ動ける
- ハンマーを**1回だけ**使え、使うと壁のマスに入れる（かかる時間は同じ1秒）
- `S` から `G` へ行く最短の時間を求める。行けなければ $-1$

#### 制約
- $2 \le H, W \le 1000$
- `S` と `G` は1つずつある

#### 愚直解
- 壊す壁を1つ決めて通路に変え、BFSをする。これを全部の壁で試す
- 壁は最大 $HW$ 個、BFSは1回 $O(HW)$ なので $O((HW)^2) = 10^{12}$ 回。間に合わない

#### 改善
1. 無駄はどこか
    - 壊す壁を変えても、壊すまでの道は毎回同じなのに、調べ直している
    - 壊した後に必要なのも「今どこにいるか」と「もう使ったこと」だけ。どの壁を壊したかは、この先に関係ない（最短の道で同じマスに戻ることはない）
2. 前提条件を満たすか
    - 同じマスでも、ハンマーが残っているかで動ける所が変わる
    - 様子は「まだ使っていない」「使った」の2種類だけ
3. どう消えるか
    - `dist[r][c][used]` として、1回だけBFSをする
    - 壁へ進めるのは `used = 0` の時だけで、進むと `used = 1` になる
4. 計算量
    - $O(HW \times 2)$ なので間に合う

#### 実装例
```C++
#include <bits/stdc++.h>
using namespace std;

const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

int main() {
    int h, w;
    cin >> h >> w;
    vector<string> s(h);
    for (auto &row : s) cin >> row;

    int sr = 0, sc = 0, gr = 0, gc = 0;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (s[i][j] == 'S') { sr = i; sc = j; }
            if (s[i][j] == 'G') { gr = i; gc = j; }
        }
    }

    // dist[r][c][used]  used = ハンマーを使った回数
    vector<vector<array<int, 2>>> dist(h, vector<array<int, 2>>(w, {-1, -1}));
    queue<array<int, 3>> que;
    dist[sr][sc][0] = 0;
    que.push({sr, sc, 0});

    while (!que.empty()) {
        auto [r, c, used] = que.front();
        que.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;

            int nused = used;
            if (s[nr][nc] == '#') nused++; // 壁に入るにはハンマーを使う
            if (nused > 1) continue;
            if (dist[nr][nc][nused] != -1) continue;

            dist[nr][nc][nused] = dist[r][c][used] + 1;
            que.push({nr, nc, nused});
        }
    }

    int a = dist[gr][gc][0], b = dist[gr][gc][1];
    int ans;
    if (a == -1) ans = b;
    else if (b == -1) ans = a;
    else ans = min(a, b);
    cout << ans << endl;
}
```

### 補足
- 答えは、ゴールの全部の様子の中で一番小さいもの。1つの様子だけ見ないこと
