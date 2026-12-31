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
using vvpll = vector<vpll>;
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
    ll n, s, sum = 0; cin >> n >> s;
    vl a(2*n);
    rep(i, n) {
        cin >> a[i];
        a[i+n] = a[i];
        sum += a[i];
    }
    s %= sum;

    if(s == 0) {
        yes;
        return 0;
    }

    ll r = 0;
    ll t = 0;

    rep(l, 2 * n) {
        while(r < 2 * n) {
            if(t + a[r] == s) {
                yes;
                return 0;
            }else if(t + a[r] < s) {
                t += a[r];
                r ++;
            }else {
                break;
            }
        }

        if(l == r) r ++;
        else t -= a[l];
    }
    no;

    return 0;
}