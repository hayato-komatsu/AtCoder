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
    ll n, m; cin >> n >> m;
    set<pll> s, t, ss, ans; // r が小さいもの順、同じなら c が小さいもの順

    rep(i, n) {
        ll sr, sc; cin >> sr >> sc;
        s.insert({sr, sc});
    }
    rep(i, m) {
        ll tr, tc; cin >> tr >> tc;
        t.insert({tr, tc});
    }

    ll dx = t.begin()->first - s.begin()->first;
    ll dy = t.begin()->second - s.begin()->second;

    for(auto [r, c] : s) {
        ll nr = r + dx;
        ll nc = c + dy;
        if(t.count({nr, nc})) {
            ss.insert({nr, nc});
        }else {
            cout << -1 << endl;
            return 0;
        }
    }

    ans.insert({dx, dy});

    auto show = [&]() -> void {
        for(auto [r, c] : t) {
            cout << r << " " << c << endl;
        }
        return ;
    };

    // 右下で今度は試す
    dx = t.rbegin()->first - s.rbegin()->first;
    dy = t.rbegin()->second - s.rbegin()->second;

    for(auto [r, c] : s) {
        ll nr = r + dx;
        ll nc = c + dy;
        if(t.count({nr, nc})) {
            ss.insert({nr, nc});
        }else {
            cout << -1 << endl;
            return 0;
        }
    }

    ans.insert({dx, dy});

    if(ss == t) {
        cout << ans.size() << endl;
        for(auto [r, c] : ans) {
            cout << r << " " << c << endl;
        }
    }else {
        cout << -1 << endl;
    }

    return 0;
}