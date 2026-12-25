# Union-Find

### 概要
- いくつかの要素のグループ分けを管理し、「同じグループか」をすぐ答えるデータ構造（素集合データ構造）
- グラフの連結成分の管理や、閉路の検出によく使う
- 計算量：1回の操作が、ほぼ $O(1)$ （正しくは $O(\alpha(N))$ で、 $\alpha(N)$ は $4$ 以下と思ってよい）

### 使える前提条件
- つながりは**増えるだけ**で、切れることがない
- つながりに向きがない（A と B がつながれば、B と A もつながる）
- 合わない時
    - つながりが減っていく → 操作を逆から見て「増える」に変える
    - 向きがある → DFS か、強連結成分分解
    - 2点の距離や道順がほしい → BFS / DFS

### 消せる無駄
- 辺が増えるたびに、つながりをBFSやDFSで最初から調べ直している

### アルゴリズム
グループを木の形で持つ。木の一番上の要素（根）が、グループの代表になる。

- **同じグループか**：2つの要素から親をたどり、根が同じなら同じグループ
- **グループを合わせる**：片方の根を、もう片方の根の子にする

速くする工夫が2つある。

- 経路圧縮：根をたどったら、通った要素を根に直接つなぎ直す
- union by size：小さいグループの根を、大きいグループの根の子にする

#### ACL を使う
`#include <atcoder/dsu>` （または `<atcoder/all>` ）で使える。頂点は $0$ から始まる。

| 書き方 | すること | 計算量 |
| --- | --- | --- |
| `dsu uf(n);` | $n$ 頂点で作る | $O(n)$ |
| `uf.merge(u, v)` | $u$ と $v$ のグループを合わせる | ほぼ $O(1)$ |
| `uf.same(u, v)` | 同じグループか（`bool`） | ほぼ $O(1)$ |
| `uf.leader(u)` | $u$ のグループの代表 | ほぼ $O(1)$ |
| `uf.size(u)` | $u$ のグループの要素数 | ほぼ $O(1)$ |
| `uf.groups()` | グループごとの頂点の一覧（`vector<vector<int>>`） | $O(n)$ |

#### 自分で書く
```C++
struct UnionFind {
    vector<int> par, siz;

    UnionFind(int n) : par(n, -1), siz(n, 1) {}

    // 根を求める
    int root(int x) {
        if (par[x] == -1) return x;
        return par[x] = root(par[x]); // 経路圧縮
    }

    // 同じグループか
    bool issame(int x, int y) {
        return root(x) == root(y);
    }

    // グループを合わせる。もう同じグループなら false
    bool unite(int x, int y) {
        int rx = root(x), ry = root(y);
        if (rx == ry) return false;
        if (siz[rx] < siz[ry]) swap(rx, ry); // union by size
        par[ry] = rx;
        siz[rx] += siz[ry];
        return true;
    }
};
```

### 例題
[競プロ典型90問 012 - Red Painting](https://atcoder.jp/contests/typical90/tasks/typical90_l)

#### 問題
$H \times W$ のマス目があり、最初は全部白い。 $Q$ 個の操作を順に行う。

- `1 r c`：マス $(r, c)$ を赤くぬる（同じマスは2回ぬられない）
- `2 ra ca rb cb`：2つのマスが両方とも赤で、赤いマスだけを上下左右に通って行き来できるか答える

#### 制約
- $1 \le H, W \le 2000$
- $1 \le Q \le 10^5$

#### 愚直解
- 質問のたびに、赤いマスの上をBFSで調べる
- 赤いマスは最大 $Q$ 個なので、1回 $O(Q)$ 、全部で $O(Q^2) = 10^{10}$ 回。間に合わない

#### 改善
1. 無駄はどこか
    - 1マスぬって変わるのは、そのマスと上下左右のつながりだけ。なのに、質問のたびに全部のつながりを調べ直している
    - 知りたいのは「行き来できるか」だけで、道順はいらない
2. 前提条件を満たすか
    - 赤いマスが白に戻ることはないので、つながりは増えるだけ
    - 行き来に向きはない
3. どう消えるか
    - ぬった時に、上下左右の赤いマスとグループを合わせる。質問では同じグループかを見る
    - マス $(r, c)$ は $r \times W + c$ という1つの番号にする
4. 計算量
    - 準備 $O(HW)$ と、1回ほぼ $O(1)$ の操作が $Q$ 回なので間に合う

#### 実装例
```C++
#include <bits/stdc++.h>
#include <atcoder/dsu>
using namespace std;

const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

int main() {
    int h, w, q;
    cin >> h >> w >> q;
    atcoder::dsu uf(h * w);
    vector<vector<bool>> red(h, vector<bool>(w, false));

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int r, c;
            cin >> r >> c;
            r--; c--;
            red[r][c] = true;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
                if (red[nr][nc]) uf.merge(r * w + c, nr * w + nc);
            }
        } else {
            int ra, ca, rb, cb;
            cin >> ra >> ca >> rb >> cb;
            ra--; ca--; rb--; cb--;
            bool ok = red[ra][ca] && red[rb][cb] && uf.same(ra * w + ca, rb * w + cb);
            cout << (ok ? "Yes" : "No") << "\n";
        }
    }
}
```

### 補足
- 同じマスを聞かれることがあるので、赤いかどうかも調べる。白いマスでも、自分自身とは同じグループになってしまう
