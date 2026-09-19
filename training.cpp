#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vb = vector<bool>;
using vvb = vector<vb>;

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
const int dr[] = {-1, 1, 0, 0, -1, -1, 1, 1};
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

int main() {
    ll n, m, k, x, y;
    cin >> n >> m >> k >> x >> y;
    vl a(n), b(m);
    rep(i, n) cin >> a[i];
    rep(i, m) cin >> b[i];

    sort(all(a));
    sort(all(b));

    int i = 0, j = 0;

    while(i < n and j < m) {
        if(a[i] >= b[j]) { // bの方が安い
            if(b[j] %= k == 0) {
                y -= b[j] / k;
            }else {
                y -= b[j] / k + 1;
                x += k - b[j] % k;
            }
            j++;
        }else {
            
        }
        if(y == 0 or j == m) { // もしk券ない
            while(i < n and x > 0) { // 1枚券頑張る
                if(x >= a[i]) {
                    x -= a[i];
                    i ++;
                } 
            }
        }else {

        }
    }

    cout << i + j << endl;

    return 0;
}