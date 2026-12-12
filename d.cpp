#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
using mint = modint998244353;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vvvl = vector<vvl>;
using vm = vector<mint>;
using vvm = vector<vector<mint>>;
using vvvm = vector<vector<vector<mint>>>;
using vpll = vector<pll>;
using vd = vector<double>;
using vld = vector<ld>;
using vb = vector<bool>;
using vvb = vector<vb>;
using vs = vector<string>;

#define rep(i, n) for (ll i = 0; i < (n); ++i)
#define rep3(i, m, n) for (ll i = (ll)(m); i < (ll)(n); ++i)
#define repr(i, n) for (ll i = (ll)(n) - 1; i >= 0; --i)

#define all(v) (v).begin(), (v).end()
#define rall(v) (v).rbegin(), (v).rend()

#define yes cout << "Yes" << "\n"
#define no cout << "No" << "\n"

// 無限大の値
const ll INF = 1LL << 60;

// 近傍配列 (上下左右、斜め)
const int dr[] = {-1, 1, 0, 0, -1, 1, 1, -1};
const int dc[] = {0, 0, -1, 1, -1, 1, -1, 1};

void showvl(const vl &v) {
    ll n = v.size();
    rep(i, n) cout << v[i] << " ";
    cout << endl;
}

void showvvl(const vvl &v) {
    ll n = v.size();
    rep(i, n) showvl(v[i]);
}

bool inside(int r, int c, int H, int W) {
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
    // 愚直：全部屋をシミュレーション
    // 人と人とが合流する所さえ見ればよい
    // それは入り次数が2以上の点でしかありえない
    // その点からさかのぼって同じ距離にある点同士は x, y
    // つまり
    // 逆グラフを定義
    // 出次数2以上の点を探す
    // その点から進んで等距離の点同士をカウント

    // 今、どの頂点がどの部屋にいるかを考えている
    // 主客転倒で、この部屋がどの頂点に居られるのかを考えてみる

    // 人がいる部屋数が収束したときそれぞれの部屋でコンビネーションしたらええか

    ll n; cin >> n;
    vl p(n), outdeg(n);
    vvl g(n);

    rep(i, n) {
        cin >> p[i];
        p[i] --;
        g[i].push_back(p[i]);
    }

    map<pll, vl> dp; // 部屋、時刻で誰がおるか

    rep(i, n) dp[{i, i}].push_back(i);

    rep(j, n) {
        map<pll, vl> ndp;

        for(auto [key, val] : dp) {
            auto [r, t] = key;
            for(ll nr : g[r]) {
                ndp[{nr, t + 1}] = val;
                for(ll x : dp[r])
            }

        }
    }

    ll ans = 0;
    rep(i, n) {
        if(outdeg[i] < 2) continue;

        queue<ll> que;
        vl dist(n, -1);
        map<ll, ll> mp;
        // 距離とその個数
        que.push(i);
        dist[i] = 0;
        mp[0] = 1;

        while(!que.empty()) {
            ll v = que.front();
            que.pop();

            for(ll nv : rg[v]) {
                dist[nv] = dist[v] + 1;
                mp[dist[nv]] ++;
                ans += mp[dist[nv]] - 1;
                que.push(nv);
            }
        }
    }

    cout << ans << endl;

    return 0;
}