# DFS（深さ優先探索）

### 概要
- 行ける所まで深く進み、行き止まりになったら1つ戻って別の道を調べるアルゴリズム
- 再帰関数か `stack` で書く
- 計算量： $O(V + E)$

### 使える前提条件
- 知りたいのが「行けるか」「つながっているか」「子の結果をまとめた値」など、最短とは関係ないこと
- 1つの場所は1回調べれば十分（どの道で来たかは、この先に関係ない）
- 合わない時
    - 最短の手数がほしい → BFS
    - 道順も大事 → 印を戻すDFS全探索
    - 辺が途中で増える → Union-Find

### 消せる無駄
- 同じ場所を、別の道で来るたびに調べ直している

### アルゴリズム
1. 今いる頂点 $v$ に、訪問済みの印をつける
2. $v$ の隣の頂点を順に見て、印がなければそこへ進む（1に戻る）
3. 進む所がなくなったら、1つ前の頂点に戻る

書き方は3つある。

#### 書き方1：再帰関数
グラフと印を、グローバル変数で持つ。

```C++
vector<vector<int>> g;
vector<bool> seen;

void dfs(int v) {
    seen[v] = true;
    for (int nv : g[v]) {
        if (!seen[nv]) dfs(nv);
    }
}
```

#### 書き方2：ラムダ式の再帰
`main` の中に書けるので、グローバル変数がいらない。

```C++
auto dfs = [&](auto self, int v) -> void {
    seen[v] = true;
    for (int nv : g[v]) {
        if (!seen[nv]) self(self, nv);
    }
};
dfs(dfs, 0);
```

- `auto self`：ラムダ式は自分の名前を中で呼べないので、自分自身を引数でもらう。呼ぶ時も `self(self, nv)` と書く
- `[&]`：外側の変数（`g` や `seen` ）を、そのまま使ったり書きかえたりできるようにする
- `-> void`：何を返すかを書く。値を返すなら `-> int` などにする

#### 書き方3： `stack`
再帰が深くなりすぎて落ちる心配がない。

```C++
stack<int> st;
st.push(0);
while (!st.empty()) {
    int v = st.top();
    st.pop();
    if (seen[v]) continue; // 取り出した時に、もう訪問済みなら飛ばす
    seen[v] = true;
    for (int nv : g[v]) {
        if (!seen[nv]) st.push(nv); // 後に入れたものが先に調べられる
    }
}
```

### 例題
[ABC284 C - Count Connected Components](https://atcoder.jp/contests/abc284/tasks/abc284_c)

#### 問題
- $N$ 頂点 $M$ 辺の無向グラフの、連結成分（つながっているかたまり）の個数を求める

#### 制約
- $1 \le N \le 100$
- $0 \le M \le N(N-1)/2$

#### 愚直解
- 2つの頂点の組ごとに「行き来できるか」を、道を全部試して調べる
- 道の数は指数的に増えるので間に合わない

#### 改善
1. 無駄はどこか
    - 行けるかどうかだけなら、同じ頂点に別の道で来ても、その先に行ける所は同じ。2回目からは調べなくてよい
    - さらに、1つの頂点から行ける頂点は全部同じかたまりなので、組ごとに調べ直さなくてよい
2. 前提条件を満たすか
    - 最短は関係なく、つながっているかだけ分かればよい
3. どう消えるか
    - まだ印のない頂点からDFSを始めると、そのかたまり全部に印がつく
    - だから、DFSを始めた回数がかたまりの個数になる
4. 計算量
    - $O(N + M)$

#### 実装例
```C++
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<bool> seen(n, false);
    auto dfs = [&](auto self, int v) -> void {
        seen[v] = true;
        for (int nv : g[v]) {
            if (!seen[nv]) self(self, nv);
        }
    };

    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        dfs(dfs, i); // i とつながる頂点、全部に印がつく
        ans++;
    }
    cout << ans << endl;
}
```

### 補足
#### 全探索のDFSとのちがい
- 道順を全部調べたい時は、戻る時に印を消す（バックトラック）。同じ頂点を別の道でも通れるようになる
- その代わり、調べる数は爆発的に増える。だめだと分かった枝をそこで切る「枝刈り」で減らす

```C++
// 頂点を1回ずつ全部通る道の数を ans に数える（count = 今までに通った頂点の数）
auto dfs = [&](auto self, int v, int count) -> void {
    if (count == n) {
        ans++;
        return;
    }
    seen[v] = true;
    for (int nv : g[v]) {
        if (!seen[nv]) self(self, nv, count + 1);
    }
    seen[v] = false; // 印を元に戻す
};
dfs(dfs, 0, 1);
```
