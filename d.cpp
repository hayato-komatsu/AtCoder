#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vvvl = vector<vvl>;
using vb = vector<bool>;
using vvb = vector<vb>;
using vs = vector<string>;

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

int main(){
    ll n, q; cin >> n >> q;
    vl l(n), r(n), suml(n), sumr(n);
    l[0] = INF; r[n-1] = INF;
    rep3(i, 1, n) cin >> l[i];
    rep(i, n-1) cin >> r[i];

    suml[n-1] = l[n-1]; sumr[0] = r[0];
    rep3(i, 1, n) sumr[i] = min(r[i], sumr[i-1]);
    for(ll i = n-2; i >= 0; --i) suml[i] = min(l[i], suml[i+1]);

    while(q--) {
        ll s, t; cin >> s >> t;
        s--; t--;
        ll ans;

        if(t < s) {
            ans = min(l[s], r[s] + suml[s]);
        }else{
            ans = min(r[s], l[s] + sumr[s]);
        }

        cout << ans << endl;
    }
    

    return 0;
}
