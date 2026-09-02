# Union-Find(素集合データ構造)
- 複数の要素が「同じグループに属しているか」を高速に管理・判定するためのデータ構造
- グラフの連結成分の管理や、閉路の検出に非常によく使われる

- 提供される操作は以下の2つのみであり、後からグループを切り離すことはできない
    - `unite(x, y)`
        - 併合
        - 要素 $x$ のグループと、要素 $y$ のグループを $1$ つに統合する
    - `issame(x, y)`
    - 判定
    - 要素 $x$ と要素 $y$ が同じグループに属しているか（連結か）を調べる
- 内部では各グループを木構造として管理している
- 根（root）: 木の最頂点にある要素
- 2つの要素からそれぞれ親を上に辿っていき、最終的に到達する根が一致すれば、同じグループであると判定する
- 統合の処理: 片方の木の根から、もう片方の木の根に対して辺を張ることでグループを合体させる

### C++での実装
構造体で実装する。実装が難しいので以下をコピーして使えれば十分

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