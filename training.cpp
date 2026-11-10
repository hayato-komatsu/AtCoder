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
    vl a(n);
    rep(i, n) cin >> a[i];
    vector<vpll> dist(n, vpll (n, {INF, 0}));
    // pair : 距離、-価値の総和

    rep(i, n) dist[i][i] = {0, 0};

    vs s(n);
    rep(i, n) {
        cin >> s[i];
        rep(j, n) {
            if(s[i][j] == 'Y') {
                dist[i][j] = {1, -a[j]};
            }
        }
    }

    rep(k, n) {
        rep(i, n) {
            rep(j, n) {
                if(dist[i][k].first == INF or dist[j][k].first == INF) continue;

                if(dist[i][j].first > dist[i][k].first + dist[k][j].first) {
                    dist[i][j].first = dist[i][k].first + dist[k][j].first; 
                    dist[i][j].second = min(dist[i][j].second, dist[i][k].second + dist[k][j].second);
                }
            }
        }
    }

    ll q; cin >> q;
    vl u(q), v(q);
    rep(l, q) {
        cin >> u[l] >> v[l];
        u[l] --;
        v[l] --;

        if(dist[u[l]][v[l]].first == INF) cout << "Impossible" << endl;
        else {
            cout << dist[u[l]][v[l]].first << " " << -dist[u[l]][v[l]].second + a[u[l]] << endl;
        }
    }



    return 0;
}