# 01-BFS
- グラフの辺のコストが $0$ または $1$ の2種類のみである場合に、単一始点最短経路を $O(V + E)$ で求められるアルゴリズム
- `std::deque` を使う
- 辺のコストに応じて挿入位置を変え、両端キュー内を昇順に保つ
- 訪問済みフラグではなく、最短距離配列を用いる

### アルゴリズム
1. 初期化
    - 各頂点への最短距離配列 $dist$ を**十分大きい値**で初期化する
    - スタート地点 $s$ の距離を $dist[s] = 0$ とする
    - **両端キュー**を用意し、スタート地点 $s$ をプッシュする
2. 探索ループ（両端キューが空になるまで繰り返す）
    - キューの先頭から現在の頂点 $u$ を取り出す
    - $u$ に隣接する各辺 $(u \to v, \text{cost})$ を順番に調べる
    - $dist[v] > dist[u] + cost$ の場合（より短い経路が見つかった場合）
        - $dist[v] = dist[u] + cost$ に更新する
        - $cost = 0$ であれば、 $v$ を両端キューの**先頭**に挿入する
        - $cost = 1$ であれば、 $v$ を両端キューの**末尾**に挿入する

### 実装
```C++
struct edge {
    int to;
    int cost;
};

int main() {
    int n = 4; // 頂点の数

    // 隣接行列によるグラフ表現
    vector<vector<edge>> g = {
        {{1, 1}, {2, 0}}, // 0番から 1へ(コスト1), 2へ(コスト0)
        {{2, 0}, {3, 1}}, // 1番から 2へ(コスト0), 3へ(コスト1)
        {{3, 1}},         // 2番から 3へ(コスト1)
        {}                // 3番からはどこにも行けない
    };

    vi dist(n, INF);

    deque<int> dq;

    dist[0] = 0;
    dq.push_back(0);

    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();

        for (auto e : g[v]) {
            int next_v = e.to;
            int cost = e.cost;

            // より短い経路が見つかった場合のみ更新
            if(dist[next_v] > dist[v] + cost) {
                dist[next_v] = dist[v] + cost;

                if(cost == 0) dq.push_front(next_v);
                else dq.push_back(next_v);
            }
        }
    }

    // 結果出力
    rep(i, n) {
        if(dist[i] == INF) // i は到達不能
        else // iへの最短距離は dist[i]
    }
}
```