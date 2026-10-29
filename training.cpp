#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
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
    rep(i, n) cout << v[i] << (i + 1 == n ? "" : " ");
    cout << "\n";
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
    string s; cin >> s;
    vl pos;

    ll cnt = 0;
    rep(i, n) {
        if(s[i] == '1') {
            cnt ++;
            pos.push_back(i);
        }
    }
    ll idx = cnt / 2;

    ll ans = 0;
    rep(i, pos.size()) {
        ans += abs(pos[i] - pos[idx]) - abs(i - idx);
    }

    cout << ans << endl;

    return 0;
}