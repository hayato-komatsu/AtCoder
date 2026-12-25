# 多始点BFS（Multi-source BFS）
- 通常は1つの頂点から始めるBFSを、複数のスタート地点から同時に始めるアルゴリズム
- ある集合に含まれる複数の地点のうち、どれか1つから最も近い場所までの最短距離を求めたいときに威力を発揮する
- 毎回BFSをやり直すより圧倒的に速い

### アルゴリズム
- 通常のBFSとの違いは、初期化でキューに要素を入れる部分だけ
1. 初期化
    - 訪問済みフラグを用意し、初期値（未訪問を表す $-1$ など）で埋める
    - キューを用意し、**全ての**スタート地点をプッシュする
2. 探索ループ（キューが空になるまで繰り返す）
    - キューの先頭から現在の頂点 $u$ を取り出す
    - $u$ に隣接する頂点 $v$ を順番に調べる
    - $v$ が未訪問であれば訪問済みにし、 $v$ をキューに追加する

### 実装例
- 複数ある特定のマスコスト $0$ の地点から、各マスへの最短手数を求める基本形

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