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

- 書き方は3つある

#### 書き方1：再帰関数
- グラフと印を、グローバル変数で持つ

```C++
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i,n) for(ll i=0;i<(n);i++)

// グローバル変数、または引数でグラフと訪問フラグを管理する
vector<vector<ll>> g;
vector<bool> seen;

void dfs(ll v) {
    seen[v] = true; // 現在の頂点 v を訪問済みにする

    // 頂点 v から行けるすべての頂点 next_v を調べる
    for (ll next_v : g[v]) {
        if (seen[next_v]) continue; // 訪問済みならスルー
        dfs(next_v); // 行き止まるまで、さらに奥深くへ再帰的に進む
    }
}

int main() {
    ll n = 4;
    g = {{1, 2}, {2, 3}, {3}, {}};
    seen.assign(n, false); // 全て未訪問(false)で初期化

    dfs(0); // 頂点0から探索スタート
}
```

#### 書き方2：ラムダ式の再帰
- `main` の中に書けるので、グローバル変数がいらない

```C++
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ll n = 5; // 頂点数
    vector<vector<ll>> g(n);
    g[0] = {1, 2};
    g[1] = {3, 4};

    vector<bool> visited(n, false);

    auto dfs = [&](auto self, ll v) -> void {
        visited[v] = true;

        for (ll next_v : g[v]) {
            if (!visited[next_v]) {
                self(self, next_v); // 次の頂点へ再帰
            }
        }
    };

    dfs(dfs, 0);

    return 0;
}
```

- `auto self`：ラムダ式は自分の名前を中で呼べないので、自分自身を引数でもらう
- 呼ぶ時も `self(self, 次の状態)` と書く
- `[&]`：外側の変数（`g` や `visited` ）を、そのまま使ったり書きかえたりできるようにする
- `-> void`：何を返すかを書く
- 値を返すなら `-> ll` などにする

#### 書き方3： `stack`
- 再帰が深くなりすぎて落ちる心配がない

```C++
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i,n) for(ll i=0;i<(n);i++)

int main() {
    ll n = 4;
    vector<vector<ll>> g = {{1, 2}, {2, 3}, {3}, {}};
    vector<bool> seen(n, false);
    
    stack<ll> stk; // 探索用のスタック

    // 初期化（スタート地点をスタックに入れて訪問済みにする）
    stk.push(0);

    while (!stk.empty()) {
        ll v = stk.top(); // スタックの先頭（一番最後に入れた要素）を取り出す
        stk.pop();

        if (seen[v]) continue; // 取り出したとき、すでに訪問済みならスルー
        seen[v] = true;

        // 次に行ける頂点をスタックに積む
        for (ll next_v : g[v]) {
            if (seen[next_v]) continue;
            stk.push(next_v); // 後から入れたものが先に探索される
        }
    }
}
```

### 例題
- [ABC284 C - Count Connected Components](https://atcoder.jp/contests/abc284/tasks/abc284_c)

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
    - 行けるかどうかだけなら、同じ頂点に別の道で来ても、その先に行ける所は同じ
    - 2回目からは調べなくてよい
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
ll n, m; cin >> n >> m;
vvl g(n);
rep(i, m) {
    ll u, v; cin >> u >> v;
    u--; v--;
    g[u].push_back(v);
    g[v].push_back(u);
}

vb seen(n, false);

auto dfs = [&](auto self, ll v) -> void {
    seen[v] = true;
    for(ll nv : g[v]) {
        if(!seen[nv]) self(self, nv);
    }
};

ll ans = 0;
rep(i, n) {
    if(seen[i]) continue;
    dfs(dfs, i); // i とつながる頂点、全部に印がつく
    ans++;
}

cout << ans << endl;
```

### 補足
#### 全探索のDFSとのちがい
- 道順を全部調べたい時は、戻る時に印を消す（バックトラック）
- 同じ頂点を別の道でも通れるようになる
- その代わり、調べる数は爆発的に増える
- だめだと分かった枝をそこで切る「枝刈り」で減らす

```C++
auto dfs = [&](auto self, ll v, ll count) -> void {
    // 終了条件（ベースケース）
    if (count == n) {
        ans++;
        return;
    }

    // 状態の適用（訪問済みにする）
    seen[v] = true;

    // 次の状態へ遷移
    for (ll to : g[v]) {
        if (!seen[to]) {
            self(self, to, count + 1);
        }
    }

    // 【最重要】状態の巻き戻し（バックトラック）
    seen[v] = false;
};

dfs(dfs, 0, 1);
```
