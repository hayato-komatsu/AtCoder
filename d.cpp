#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vd = vector<double>;
using vld = vector<ld>;
using vvvl = vector<vvl>;
using vpll = vector<pll>;
using vb = vector<bool>;
using vvb = vector<vb>;
using vs = vector<string>;
using mint = modint998244353;

#define rep(i,n) for(ll i=0;i<(n);++i)
#define rep3(i, m, n) for (ll i = (ll)(m); i < (ll)(n); ++i)
#define repr(i, n) for (ll i = (ll)(n) - 1; i >= 0; --i)

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define yes cout << "Yes" << endl
#define no cout << "No" << endl

// 無限大の値
const ll INF = 1LL << 60;

// 近傍配列
const int dr[] = {-1, 1, 0, 0, -1, 1, 1, -1};
const int dc[] = {0, 0, -1, 1, -1, 1, -1, 1};

void showvl(vl &v) {
    ll n = v.size();
    cout << endl;
    rep(i, n) cout << v[i] << " ";
    cout << endl;
}

void showvvl(vvl &v) {
    ll n = v.size();
    cout << endl;
    rep(i, n) showvl(v[i]);
}

bool inside(int r, int c, int H, int W) { // グリッド範囲内判定関数
    return 0 <= r && r < H && 0 <= c && c < W;
}

void rotate(vector<string> &s) {
    int n = (int)s.size();
    vector<string> ans = s;

    rep(i, n) {
        rep(j, n) {
            ans[j][n - 1 - i] = s[i][j];
        }
    }
    s = ans;
}

double normd(double a, double b) { return a * a + b * b; }

ll normll(ll a, ll b) { return a * a + b * b; }

int main() {
    // コスト付きのグラフ
    // かかる時間は1分統一やから、bfsか
    // ダイクストラかわかんねえ
    // コストy以下で最速でいける方法を探す
    // 愚直解 : dfs で全探索
    // 無駄
    // ゴールまでとは関係ない道を通る
    // 既にコスト超えているのに行こうとする
    // ゴールにたどり着く上での、コストと時間を求めたい
    // コストが y 以下で、最短でつける時間知りたい
    // dp か
    // 現在いる頂点と、かかったコストの表で、そこには最短でつける時間が書いてある
    // 

    ll n, m, y; cin >> n >> m >> y;
    vl p(8);
    rep(i, 8) cin >> p[i];
    vl u(m), v(m), c(m);
    vector<vector<pll>> g(n);
    rep(i, m) {
        cin >> u[i] >> v[i] >> c[i];
        u[i] --;
        v[i] --;
        c[i] --;
        g[u[i]].push_back({v[i], c[i]}); // 行先とその色
        g[v[i]].push_back({u[i], c[i]});
    }

    ll ans = INF;

    rep(i, (1 << 8)) {
        vb f(8, false); // それぞれを買ったかどうか
        ll sum = 0;
        rep(j, 8) {
            if((i >> j) & 1) {
                f[j] = true;
                sum += p[j];
            }
        }
        if(sum > y) continue;

        // BFS
        queue<ll> que;
        vl dist(n, -1);
        que.push(0);
        dist[0] = 0;

        while(!que.empty()) {
            ll v = que.front();
            que.pop();

            for(auto [nv, color] : g[v]) {
                if(dist[nv] != -1) continue;
                if(!f[color]) continue;

                dist[nv] = dist[v] + 1;
                que.push(nv);
            }
        }
        if(dist[n - 1] != -1) ans = min(ans, dist[n - 1]);
    }

    if(ans == INF) ans = -1;
    cout << ans << endl;

    return 0;
}