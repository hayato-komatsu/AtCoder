# 多始点BFS

### 概要
- 複数の出発点から、同時に始めるBFS（Multi-source BFS）
- 各場所について「一番近い出発点までの距離」が、1回のBFSで全部求まる
- 計算量： $O(V + E)$
- マス目なら $O(HW)$

### 使える前提条件
- どの出発点から来たかを、区別しなくてよい（一番近いものだけ分かればよい）
- どの辺も重みが同じ
- 合わない時
    - 出発点ごとの距離が全部ほしい → 出発点ごとにBFS

### 消せる無駄
- 出発点ごとに、BFSを最初からやり直している

### アルゴリズム
- ふつうのBFSとのちがいは、最初に `queue` へ入れる所だけ

1. 初期化
    - 距離の配列を $-1$ （未訪問）で埋める
    - **全部の**出発点の距離を $0$ にして、`queue` に入れる
2. あとは、ふつうのBFSと同じ

- 「全部の出発点に、距離 $0$ でつながる場所」が1つあると思えば、出発点が1つのBFSと同じになる

### 例題
#### 問題
- $H \times W$ のマス目に、始点 `S` （何個でもある）、通路 `.` 、壁 `#` がある
- 上下左右に動く時、各マスから一番近い `S` までの最短手数を求める
- 行けなければ $-1$

#### 制約
- $1 \le H, W \le 1000$

#### 愚直解
- `S` ごとにBFSをして、マスごとに一番小さい距離を選ぶ
- BFSが1回 $O(HW)$ 、`S` が最大 $HW$ 個なので $O((HW)^2) = 10^{12}$ 回
- 間に合わない

#### 改善
1. 無駄はどこか
    - 遠い `S` から来た距離は、近い `S` に負けて捨てられる
    - それなのに、全部の `S` から全部のマスを調べている
2. 前提条件を満たすか
    - どの `S` から来たかは関係なく、一番近いものだけ分かればよい
    - 1歩の重みも全部同じ
3. どう消えるか
    - 全部の `S` を最初に `queue` に入れて、1回だけBFSをする
    - 近い順に広がるので、最初に来たものが一番近い `S` からの距離になる
4. 計算量
    - $O(HW)$ なので間に合う

#### 実装例
- 答えは `dist` に入る

```C++
#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

// 4方向の移動ベクトル
const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

int main() {
    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    rep(i, h) cin >> grid[i];

    // -1 は「未到達」を表す
    vvi dist(h, vi(w, -1));
    queue<pii> que;

    // 条件を満たすマスをすべてキューに入れる
    rep(i, h) {
        rep(j, w) {
            if (grid[i][j] == 'S') { // 始点条件
                dist[i][j] = 0;
                que.push({i, j});
            }
        }
    }

    // 通常のBFSループ ---
    while (!que.empty()) {
        auto [r, c] = que.front();
        que.pop();

        rep(d, 4) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            // 必ず先に範囲外チェック
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            // 障害物チェック
            if (grid[nr][nc] == '#') continue;
            // 訪問済みチェック
            if (dist[nr][nc] != -1) continue;

            // push する瞬間に距離を確定させる
            dist[nr][nc] = dist[r][c] + 1;
            que.push({nr, nc});
        }
    }

    return 0;
}
```

### 補足
- 似た問題：[ABC405 D - Escape Route](https://atcoder.jp/contests/abc405/tasks/abc405_d)（非常口を全部、最初に `queue` に入れる）
