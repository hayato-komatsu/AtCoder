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
    vl a(m), b(m), s(n);
    vvl g(n);
    rep(i, m) {
        cin >> a[i] >> b[i];
        a[i] --; b[i] --;
        g[a[i]].push_back(b[i]);
        s[a[i]] ++;
    }

    rep(i, n) sort(all(g[i]));

    ll first_i, first = -1;
    rep(i, n) {
        if(first < s[i]) {
            first = s[i];
            first_i = i;
        }
    }
    ll second_i, second = -1;
    rep(i, n) {
        if(second < s[i] and i != first_i) {
            second = s[i];
            second_i = i;
        }
    }

    ll ans_i, ans;
    rep(k, n) {
        if(k == first_i) {
            ans_i = second_i;
            ans = second;
        }else {
            ans_i = first_i;
            ans = first;
        }

        for(ll y : g[k]) {
            s[y] ++;
            if(s[y] == ans and y < ans_i) {
                ans_i = y;
            } else if(s[y] > ans) {
                ans = s[y];
                ans_i = y;
            }
        }

        cout << ans_i + 1 << endl;

        for(ll y : g[k]) {
            s[y] --;
        }

    }

    return 0;
}