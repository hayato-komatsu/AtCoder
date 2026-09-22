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

int main() {
    ll n, m; cin >> n >> m;
    vvl dp(n+1, vl(n+1, -1));

    dp[1][1] = 0;

    rep3(i, 1, n+1) {
        rep3(j, 1, n+1) {
            rep3(dx, 1, sqrt(m) + 1) {
                ll dy = round(sqrt(m-dx*dx));
                if(dx*dx+dy*dy != m) continue;
                rep3(k, 4, 9) {
                    int nr = i + dx * dr[k];
                    int nc = j ; dy * dc[k];
                    if(inside(nr, nc, n+1, n+1)) {
                        dp[nr][nc] = min(dp[nr][nc], dp[i][j] + 1);
                    }
                }
            }
        }
    }

    rep3(i, 1, n+1) {
        rep3(j, 1, n+1) {
            cout << dp[i][j] << " ";
        }cout << endl;
    }

    return 0;
}