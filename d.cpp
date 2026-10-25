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

struct edge {
    ll to;
    ll cost;
};

int main() {
    ll n, m, s, t;
    cin >> n >> m >> s >> t;
    s--; t--;

    vector<vector<edge>> g(n);
    vl a(m), b(m);
    rep(i, m) {
        cin >> a[i] >> b[i];
        a[i]--;
        b[i]--;
        g[a[i]].push_back({b[i], 1});
    }

    rep(i, n) {
        sort(all(g[i]), [](const edge& a, const edge& b) {
            return a.to < b.to;
        });
        if(g[i].size() != 0) g[i][0].cost = 0;
    }

    vl dist(n, INF);
    dist[s] = 0;
    deque<ll> dq;
    dq.push_back(s);

    while(!dq.empty()) {
        ll v = dq.front();
        dq.pop_front();

        for(auto e : g[v]) {
            ll nv = e.to;
            ll cost = e.cost;

            if(dist[nv] > dist[v] + cost) {
                dist[nv] = dist[v] + cost;

                if(cost == 0) dq.push_front(nv);
                else dq.push_back(nv);
            }
        }
    }

    if(dist[t] == INF) cout << -1 << endl;
    else cout << dist[t] << endl;


    return 0;
}