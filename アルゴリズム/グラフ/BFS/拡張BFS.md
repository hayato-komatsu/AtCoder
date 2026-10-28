# 拡張BFS

- 状態拡張BFS
- 通常の探索状態（頂点番号やマス目の座標）に追加の付加情報（状態）を次元として付け加えて探索する手法

### 通常のBFSとの違い
| 項目 | 通常のBFS | 拡張BFS |
| --- | --- | --- |
| ノードの定義 | 頂点 $v$ または 座標 $(r, c)$ | $(v, \text{状態})$ または $(r, c, \text{状態})$ |
| 距離配列 | `dist[v]` / `dist[r][c]` | `dist[v][state]` / `dist[r][c][state]` |
| 探索グラフの正体 | 元のグラフそのまま | 状態ごとに元のグラフを何層にも複製した階層グラフ |

### 例題

#### 問題
縦 $H$ 行、横 $W$ マスのグリッド状の迷路がある。上から $i$ 行目、左から $j$ 列目のマスを $(i, j)$ と表す。
各マス $(i, j)$ の状態は文字 $C_{i, j}$ で与えられ、意味は以下の通りである。
- `S` : スタート地点
- `G` : ゴール地点
- `.` : 通路マス
- `#` : 壁マス

エージェントは現在マス `S` におり、マス `G` を目指す。\
エージェントは 1 回の行動で、現在いるマスから上下左右に隣接するマスへ移動できる。移動には 1 秒かかる。

また、エージェントは **壁破りハンマー** を 1 つ持っている。

このハンマーを使うと、**探索全体を通して一度だけ**、壁マス `#` に進入してそのマスを通路マスであるかのように通過できる。

ハンマーを使用する際にも追加の時間はかからず、移動にかかる時間は通常の移動と同じ 1 秒である。

グリッドの外へ移動することはできない。

エージェントがマス `S` からマス `G` に到達するために必要な最小の所要時間（秒）を求めよ。

ただし、ゴールに到達できない場合は `-1` を出力せよ。

#### 制約
- $2 \le H, W \le 1000$
- $C_{i, j}$ は `S`, `G`, `.`, `#` のいずれか
- `S` および `G` はグリッド内にちょうど 1 つずつ存在する
- $H, W$ は整数

#### 方針
- 現在位置 $(r, c)$ と壁破壊を使ったかどうかのフラグを管理

#### 実装
```C++
struct state {
    ll r, c;
    ll cnt; // 壁破壊を使った回数
};

const ll dr[] = {-1, 1, 0, 0};
const ll dc[] = {0, 0, -1, 1};

int main() {
    ll h, w; cin >> h >> w;

    vs grid(h);
    ll sr, sc, gr, gc;

    rep(i, h) {
        cin >> grid[i];
        rep(j, w) {
            if(grid[i][j] == 'S') {
                sr = i;
                sc = j;
            }else if(grid[i][j] == 'G') {
                gr = i;
                gc = j;
            }
        }
    }

    vvvl dist(h, vvl(w, vl(2, -1)));
    queue<state> que;

    // スタート地点の設定
    dist[sr][sc][0] = 0;
    que.push({sr, sc, 0});

    while (!que.empty()) {
        auto [r, c, count] = que.front();
        que.pop();

        rep(i, 4) {
            ll nr = r + dr[i];
            ll nc = c + dc[i];

            if (!inside(nr, nc, h, w)) continue;

            char nv = grid[nr][nc];

            if (nv == '.' or nv == 'S' or nv == 'G') {
                if (dist[nr][nc][count] == -1) {
                    dist[nr][nc][count] = dist[r][c][count] + 1;
                    que.push({nr, nc, used});
                }
            }else if (nv == '#' and count == 0) {
                if (dist[nr][nc][1] == -1) {
                    dist[nr][nc][1] = dist[r][c][0] + 1;
                    que.push({nr, nc, 1});
                }
            }
        }
    }

    ll ans = INF;
    rep(i, 2) {
        if(dist[gr][gc][i] != -1) ans = min(ans, dist[gr][gc][i]);
    }
    if(ans == INF) ans = -1;

    cout << ans << endl;

    return 0;
}
```

### 計算量
- 状態数を $S$ とすると、拡張後の頂点数は $V \times S$、辺数は $E \times S$ となるため、計算量は $O((V + E) \times S)$ 