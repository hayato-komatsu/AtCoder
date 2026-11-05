# Union-Find
- 素集合データ構造
- 複数の要素が「同じグループに属しているか」を高速に管理・判定するためのデータ構造
- グラフの連結成分の管理や、閉路の検出に非常によく使われる

| 関数 | 動作 | 計算量 |
| --- | --- | -- |
| `dsu uf(n);` | $n$ 頂点で初期化 | $O(n)$ |
| `uf.merge(u, v)` | 頂点 $u$ と $v$ を同じグループに統合する（頂点は 0 からスタート） | $O(\alpha(n))$ |
| `uf.same(u, v)` | $u$ と $v$ が同じグループか判定する（`bool`）| $O(\alpha(n))$ |
| `uf.leader(u)` | 頂点 $u$ の属するグループの代表元（根）を返す | $O(\alpha(n))$ |
| `uf.size(u)` | 頂点 $u$ の属するグループの要素数を返す | $O(\alpha(n))$ |
| `uf.groups()` | 各連結成分ごとに頂点をまとめたリスト（`vector<vector<int>>`）を返す | $O(n)$ |

### C++での実装
```C++
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

int main() {
    int n = 5;
    dsu uf(n); // 0, 1, 2, 3, 4 の 5 頂点

    // 0 と 1、1 と 2 をつなぐ
    uf.merge(0, 1);
    uf.merge(1, 2);

    // 3 と 4 をつなぐ
    uf.merge(3, 4);

    // 判定
    cout << uf.same(0, 2) << "\n";  // 1
    cout << uf.same(0, 3) << "\n";  // 0

    // サイズ・代表元
    cout << uf.size(0) << "\n";    // 3 (0, 1, 2)
    cout << uf.leader(2) << "\n";  // グループの代表元番号

    // グループ一覧の取得
    vvi g = uf.groups();
    cout << "グループ数: " << g.size() << "\n"; // 2

    for (vi group : g) {
        cout << "[ ";
        for (int v : group) cout << v << " ";
        cout << "]\n";
    }
    // 出力例:
    // [ 0 1 2 ]
    // [ 3 4 ]

    return 0;
}
```


### 内部の仕組み
- 内部では各グループを木構造として管理している
- 根（root）: 木の最頂点にある要素
- 2つの要素からそれぞれ親を上に辿っていき、最終的に到達する根が一致すれば、同じグループであると判定する
- 統合の処理: 片方の木の根から、もう片方の木の根に対して辺を張ることでグループを合体させる

構造体で実装する。

```C++
struct UnionFind {
    vector<int> par, siz;

    UnionFind(int n) : par(n, -1), siz(n, 1) {}

    // 根を求める
    int root(int x) {
        if (par[x] == -1) return x;
        return par[x] = root(par[x]); // 経路圧縮
    }

    // x と y が同じグループに属するかどうか (根が一致するかどうか)
    bool issame(int x, int y) {
        return root(x) == root(y);
    }

    // x を含むグループと y を含むグループを併合する
    bool unite(int x, int y) {
        int rx = root(x), ry = root(y);
        if (rx == ry) return false; // すでに同じグループ
        // union by size
        if (siz[rx] < siz[ry]) swap(rx, ry);
        par[ry] = rx;
        siz[rx] += siz[ry];
        return true;
    }
};

int main() {
    UnionFind uf(3); // 3頂点
}
```