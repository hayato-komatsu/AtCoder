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
    int n, q; cin >> n >> q;
    vi l(q), r(q), x(q), ans(n), fix(n);
    vector<pii> seg(q+1, {-1, -1});
    rep(i, q) {
        cin >> l[i] >> r[i] >> x[i];
        l[i] --;
        r[i] --;
        ans[l[i]] ++;
        if(r[i] + 1< n) ans[r[i] + 1] --;

        int a = seg[x[i]].first;
        int b = seg[x[i]].second;
        if(a == -1 and b == -1) { // もしまだいれてないなら
            seg[x[i]] = {l[i], r[i]};
        }else { // 入っているなら、区間加算して、共通区間求めて引く
            int nl = max(a, l[i]);
            int nr = min(b, r[i]);
            if(nr - nl < 0)
        }
    }
    rep(i, n-1) {
        ans[i+1] += ans[i];
    }

    return 0;
}
