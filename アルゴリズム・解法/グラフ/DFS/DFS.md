# DFS（深さ優先探索）
- グラフや迷路などの構造において、行けるところまで深く突き進み、行き止まりになったら一歩戻って別の道を探索するテクニック
- スタック、または再帰関数を用いた実装がある

### C++での基本テンプレート
#### 【パターン1：再帰関数を用いた一般的な書き方】
直感的に書けるため、競技プログラミング等で最も広く使われている形である。

```C++
#include <bits/stdc++.h>
using namespace std;
#define rep(i,n) for(int i=0;i<(n);i++)

// グローバル変数、または引数でグラフと訪問フラグを管理する
vector<vector<int>> g;
vector<bool> seen;

void dfs(int v) {
    seen[v] = true; // 現在の頂点 v を訪問済みにする

    // 頂点 v から行けるすべての頂点 next_v を調べる
    for (int next_v : g[v]) {
        if (seen[next_v]) continue; // 訪問済みならスルー
        dfs(next_v); // 行き止まるまで、さらに奥深くへ再帰的に進む
    }
}

int main() {
    int n = 4;
    g = {{1, 2}, {2, 3}, {3}, {}};
    seen.assign(n, false); // 全て未訪問(false)で初期化

    dfs(0); // 頂点0から探索スタート
}
```
#### 【パターン2：明示的に stack を用いた書き方】
再帰関数を使わず、データ構造の stack を用いてループで処理する形である。
再帰が深すぎてスタックオーバーフローを起こす危険を回避できる。

```C++
#include <bits/stdc++.h>
using namespace std;
#define rep(i,n) for(int i=0;i<(n);i++)

int main() {
    int n = 4;
    vector<vector<int>> g = {{1, 2}, {2, 3}, {3}, {}};
    vector<bool> seen(n, false);
    
    stack<int> stk; // 探索用のスタック

    // 初期化（スタート地点をスタックに入れて訪問済みにする）
    stk.push(0);

    while (!stk.empty()) {
        int v = stk.top(); // スタックの先頭（一番最後に入れた要素）を取り出す
        stk.pop();

        if (seen[v]) continue; // 取り出したとき、すでに訪問済みならスルー
        seen[v] = true;

        // 次に行ける頂点をスタックに積む
        for (int next_v : g[v]) {
            if (seen[next_v]) continue;
            stk.push(next_v); // 後から入れたものが先に探索される
        }
    }
}
```
#### 【パターン3：ラムダ式による再帰関数】
```C++
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 5; // 頂点数
    vector<vector<int>> g(n);
    g[0] = {1, 2};
    g[1] = {3, 4};

    vector<bool> visited(n, false);

    auto dfs = [&](auto self, int v) -> void {
        visited[v] = true;

        for (int next_v : g[v]) {
            if (!visited[next_v]) {
                self(self, next_v); // 次の頂点へ再帰
            }
        }
    };

    dfs(dfs, 0);

    return 0;
}
```

* `auto self` と `self(self, ...)`
    * ラムダ式は、通常だと自分自身の名前を関数の中で呼ぶことができない。
    * そのため、引数の先頭に `auto self` を用意して、自分自身を引数とする。
    * 呼び出すときも `self(self, 次の状態)` と書く必要がある。

* `[&]`（キャプチャ）
ラムダ式の始まりにある `[&]` は、この関数の外側にある変数（`n`, `k`, `ans`, 配列など）を、
全部関数の中でそのまま使ったり書き換えたりしてよいという合意である。

* `-> void`（戻り値の明示）
再帰関数では、コンパイラがこの関数が最終的に何を返すのかを自動で推測するのが難しいため、
後ろに `-> void`（何も返さない関数という意味）や `-> int` を明示的に書く。

### DFSの応用（全探索DFS）
- 全ての候補経路、状態をしらみつぶしに調べるアルゴリズム
- 通常のDFSとの最大の違いは、探索が終わって親に戻る際、状態を元通りに戻す点
    - 「バックトラック」という

#### 実装
```C++
auto dfs = [&](auto self, int v, int count) -> void {
    // 終了条件（ベースケース）
    if (count == n) {
        ans++;
        return;
    }

    // 状態の適用（訪問済みにする）
    seen[v] = true;

    // 次の状態へ遷移
    for (int to : g[v]) {
        if (!seen[to]) {
            self(self, to, count + 1);
        }
    }

    // 【最重要】状態の巻き戻し（バックトラック）
    seen[v] = false;
};
```

#### 計算量の目安（C++）
- 全探索DFSは実行時間が爆発する
- 「枝刈り」というテクニックを使い、計算量を削減する