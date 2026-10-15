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
    rep(i, n) cout << v[i] << " ";
    cout << endl;
}

void showvvl(vvl &v) {
    ll n = v.size();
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

int main() {
    ll n, d; cin >> n >> d;
    vl x(n), y(n);
    rep(i, n) cin >> x[i] >> y[i];

    queue<ll> que;
    vb seen(n, false);

    que.push(0);
    seen[0] = true;

    while(!que.empty()) {
        ll v = que.front();
        que.pop();

        rep(i, n) {
            if(seen[i]) continue;
            ll dist = (x[v]-x[i])*(x[v]-x[i]) + (y[v]-y[i])*(y[v]-y[i]);
            if(dist <= d*d) {
                que.push(i);
                seen[i] = true;
            }
        }
    }

    rep(i, n) {
        if(seen[i]) yes;
        else no;
    }

    return 0;
}