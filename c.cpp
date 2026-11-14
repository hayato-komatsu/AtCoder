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
    vl a(n), b(n);
    rep(i, n) cin >> a[i];
    rep(i, n) cin >> b[i];

    ll start = 0, goal = n - 1;
    while(1) {
        if(a[start] == b[start]) {
            start ++;
        } else {
            break;
        }
    }

    if(start == n) {
        yes;
        return 0;
    }

    while(1) {
        if(a[goal] == b[goal]) {
            goal --;
        }else {
            break;
        }
    }

    bool flag = true;
    if(a[start] == b[goal]) {
        rep3(i, start, goal) {
            if(b[i] != a[i+1]) flag = false;
        }
        if(flag) {
            yes;
            return 0;
        }
    }
    flag = true;
    if(b[start] == a[goal]) {
        rep3(i, start, goal) {
            if(a[i] != b[i+1]) flag = false;
        }
        if(flag) {
            yes;
            return 0;
        }
    }

    no;

    return 0;
}