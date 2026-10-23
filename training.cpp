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

double normd(double a, double b) { return a * a + b * b;}

ll normll(ll a, ll b) { return a * a + b * b;}


int main() {
    ll h, w; cin >> h >> w;
    vs a(h);
    rep(i, h) cin >> a[i];

    vvl dist(h, vl(w, -1));
    queue<pll> que;
    set<pll> st1, st2;

    ll gr, gc;
    rep(i, h) {
        rep(j, w) {
            if(a[i][j] == 'S') {
                dist[i][j] = 0;
                que.push({i, j});
            }else if(a[i][j] == 'o') {
                st1.insert({i, j});
            }else if(a[i][j] == 'x') {
                st2.insert({i, j});
            }else if(a[i][j] == 'G') {
                gr = i;
                gc = j;
            }
        }
    }

    bool f = true;

    while(!que.empty()) {
        auto [r, c] = que.front();
        que.pop();

        if(a[r][c] == '?') f = !f;

        rep(i, 4) {
            ll nr = r + dr[i];
            ll nc = c + dc[i];

            if(!inside(nr, nc, h, w)) continue;
            if(a[nr][nc] == '#') continue;
            if(f) if(st2.count({nr, nc})) continue;
            else {
                if(st1.count({nr, nc})) continue;
            }
01
            dist[nr][nc] = dist[r][c] + 1;
            que.push({nr, nc});
        }
    }

    cout << dist[gr][gc] << endl;

    return 0;
}