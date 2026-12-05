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
    ll n; cin >> n;
    vvl a(n, vl(n)), dist(n, vl(n, -1));
    rep(i, n) rep(j, n) cin >> a[i][j];

    queue<pll> que;
    que.push({0, 0});
    dist[0][0] = 1;

    while(!que.empty()) {
        auto [r, c] = que.front();
        que.pop();

        rep(i, 4) {
            ll nr = r + dr[i];
            ll nc = c + dc[i];
            if(!inside(nr, nc, n, n)) continue;
            if(dist[nr][nc] != -1) continue;
            if(dist[r][c] % 2 == 1 and a[r][c] > a[nr][nc]) {
                dist[nr][nc] = dist[r][c] + 1;
                que.push({nr, nc});
            }else if(dist[r][c] % 2 == 0 and a[r][c] < a[nr][nc]) {
                dist[nr][nc] = dist[r][c] + 1;
                que.push({nr, nc});
            }
        }
    }

    cout << dist[n-1][n-1] << endl;

    return 0;
}