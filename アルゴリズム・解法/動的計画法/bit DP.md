# bit DP

- 集合の状態をビット列として表し、その状態をキーにしてメモ化・遷移を行う動的計画法
- 主に順列全探索（ $O(N!)$ ）では間に合わないが、 $N \le 20$ 程度と小さい問題に対して用いられ、計算量を $O(2^N \cdot \text{多項式}(N))$ まで劇的に削減する

### 例題1
- 到達可能性判定問題


### 例題2
- 巡回セールスマン問題（TSP）

#### 問題
$N$ 個の都市があり、都市 $i$ から都市 $j$ への移動コストが $cost[i][j]$ で与えられる。都市0からスタートし、すべての都市を1度ずつ訪れて都市0に戻る最小コストを求めよ。

#### DPの定義

$$
dp[\text{mask}][v] := \text{訪れた都市の集合が mask で、現在都市 } v \text{ にいるときの最小コスト}
$$

#### アルゴリズム
1. 状態テーブル $dp[mask][v]$ ( $2^N \times N$ )を作成
2. 各要素を $\infty$ で初期化
3. $dp[1][0] = 0$ と初期化
4. $mask$ を $0$ から $2^N - 1$ まで昇順に走査
    - $dp[mask][v]$ が $\infty$ でない各都市 $v$ について、まだ訪れていない都市 $u$ を探索
    - 次の訪問先 $u$ を加えた新集合 $nxt$ に対し、状態テーブルを更新
    $dp[nxt][u] = \min(dp[nxt][u], dp[mask][v] + dist[v][u])$
5. 全ての都市を訪れた状態の各終点 $v$ について、最後に出発点0へ戻るコストを加算し、その最小値を解とする
   $ans = \min_{0 \le v \le N} (dp[2^N - 1][v] + dist[v][0])$
#### 実装
```C++
ll n; cin >> n;
vvl cost(n, vl(n));
rep(i, n) rep(j, n) cin >> cost[i][j];

vvl dp(1 << n, vl(n, INF));
dp[1][0] = 0;

rep(mask, (1 << n)) {
    rep(v, n) {
        if(dp[mask][v] == INF) continue;

        rep(u, n) {
            // 都市 u が未訪問か確認
            if(!((mask >> u) & 1)) {
                ll nxt = mask | (1 << u);
                dp[nxt][u] = min(dp[nxt][u], dp[mask][v] + dist[v][u]);
            }
        }
    }
}

ll ans = INF;
rep(v, n) ans = min(ans, dp[(1 << n) - 1][v] + dist[v][0]);

cout << ans << endl;
```