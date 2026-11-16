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

double normd(double a, double b) { return a * a + b * b; }

ll normll(ll a, ll b) { return a * a + b * b; }

int main() {
    ll n, m; cin >> n >> m;
    vl u(m), v(m);
    dsu uf(n);
    rep(i, m) {
        cin >> u[i] >> v[i];
        u[i] --;
        v[i] --;
        uf.merge(u[i], v[i]);
    }
    ll k; cin >> k;
    vl x(k), y(k);
    map<pll, ll> mp;
    rep(i, k) {
        cin >> x[i] >> y[i];
        x[i] --;
        y[i] --;
        ll l1 = uf.leader(x[i]);
        ll l2 = uf.leader(y[i]);

        mp[{l1, l2}] = 1;
        mp[{l2, l1}] = 1;
    }

    ll q; cin >> q;
    while(q--) {
        ll a, b; cin >> a >> b;
        a --;
        b --;
        ll l1 = uf.leader(a);
        ll l2 = uf.leader(b);

        if(mp[{l1, l2}] == 1) no;
        else yes;
    }


    return 0;
}