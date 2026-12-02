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
<<<<<<< HEAD
    ll n, q; cin >> n >> q;
    vl a(n);
    rep(i, n) cin >> a[i];
    sort(all(a));

    while(q--) {
        ll x, y; cin >> x >> y;

        auto it = lower_bound(all(a), x + y);
        
    }
=======
    ll n;
    string s;
    cin >> n >> s;

    ll ans = 0;
    ll r = 0;
    ll t = 0; // A - B, 1 以上であれば条件を満たすことになる

    rep(l, n) {
        while(r < n and t >= 0) {
            if(s[r] == 'A') t ++;
            else if(s[r] == 'B') t --;
            r ++;
            if(t >= 1) ans ++;
        }

        if(l == r) r ++;
        else {
            if(s[l] == 'A') t --;
            else if(s[l] == 'B') t ++;
        }
    }

    cout << ans << endl;
>>>>>>> 3ae4c62b96f3a667c0ccc1c2eb775c77b1489a7b

    return 0;
}