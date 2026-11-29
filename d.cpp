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
    ll n; cin >> n;
    vvl dp(n+1, vl(n+2, INF));
    dp[0][1] = 0; // 初期状態 0 ではレベル1で消費体力は0 

    vl l(n), p(n);

    rep(i, n) cin >> l[i] >> p[i];

    if(l[n-1] > n + 1) {
        cout << -1 << endl;
        return 0;
    }

    rep(i, n-1) {
        rep3(j, 1, n+2) {
            if(dp[i][j] == INF) continue;

            // i が何体目のモンスターか
            // j がレベル
            if(j >= l[i]) {
                if(j+1 > n+1) continue;
                dp[i+1][j+1] = min(dp[i+1][j+1], dp[i][j] + p[i]);
            }
            dp[i+1][j] = min(dp[i+1][j], dp[i][j]);
        }
    }

    ll ans = INF;
    rep3(j, l[n-1], n+2) {
        ans = min(ans, dp[n-1][j] + p[n-1]);
    }

    if(ans == INF) cout << -1 << endl;
    else cout << ans << endl;

    return 0;
}