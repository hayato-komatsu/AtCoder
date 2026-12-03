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

struct state {
    ll v;
    ll dx;
    ll dy;
};

int main() {
    ll n, m; cin >> n >> m;
    vl a(m), b(m), x(m), y(m);
    vector<vector<state>> g(n);

    rep(i, m) {
        cin >> a[i] >> b[i] >> x[i] >> y[i];
        a[i] --;
        b[i] --;
        g[a[i]].push_back({b[i], x[i], y[i]});
        g[b[i]].push_back({a[i], -x[i], -y[i]});
    }

    queue<ll> que;
    vb seen(n, false);
    que.push(0);
    seen[0] = true;
    vpll ans(n);
    ans[0] = {0, 0};

    while(!que.empty()) {
        ll v = que.front();
        que.pop();

        for(auto [nv, dx, dy] : g[v]) {
            if(seen[nv]) continue;
            seen[nv] = true;
            ans[nv] = {ans[v].first + dx, ans[v].second + dy};
            que.push(nv);
        }
    }

    rep(i, n) {
        if(!seen[i]) cout << "undecidable" << endl;
        else cout << ans[i].first << " " << ans[i].second << endl;
    }


    return 0;
}