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
    ll w, h, n; cin >> w >> h >> n;
    vl p(n), q(n);
    vpll dict(n);
    rep(i, n) {
        cin >> p[i] >> q[i];
        dict[i] = {p[i], q[i]};
    }

    sort(all(dict));

    ll A; cin >> A;
    vl a(A);
    rep(i, A) cin >> a[i];
    ll B; cin >> B;
    vl b(B);
    rep(i, B) cin >> b[i];

    ll m = INF;
    ll M = -1;

    rep(i, A-1) {
        ll ok = 0;
        ll ng = n + 1;
        while(abs(ok - ng) > 1) {
            ll mid = (ok + ng) / 2;
            if(dict[mid].first < a[i]) ok = mid;
            else ng = mid;
        }
        map<ll, ll> mp;
        for(ll k = ok; dict[k].first <= a[i+1]; ++k) {
            auto it = upper_bound(all(b), dict[k].second);
            ll idx = it - b.begin();
            mp[idx] ++;
            m = min(m, mp[idx]);
            M = max(M, mp[idx]);
        }
    }

    cout << m << " " << M << endl;

    return 0;
}