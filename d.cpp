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
    rep(i, (ll)v.size()) cout << v[i] << " ";
    cout << endl;
}

void showvvl(vvl &v) {
    rep(i, (ll)v.size()) showvl(v[i]);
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
    ll n;
    string s;
    cin >> n >> s;

    vvl sum(n, vl(3));
    sum[s[0] - 'A'][0] ++;
    rep3(i, 1, n) {
        sum[i][s[i] - 'A'] ++;
        rep(j, 3) {
            sum[i][j] += sum[i-1][j];
        }
    }

    ll ans = 0;
    map<char, ll> mp;
    ll r; // 右の境界

    rep(i, n) {
        ll t = 1;
        rep(j, 3) {
            t *= sum[n-1][j] - sum[i][j];
        }
        if(t == 0) {
            r = i - 1;
            break;
        }
    }

    rep(i, n) {
        // i は左の境界線が含む文字
        mp[s[i]] ++;
        if(mp['A'] * mp['B'] * mp['C'] == 0) continue;

        // 右の境界線を二分探索
        ll ok = n;
        ll ng = i;

        while(abs(ok - ng) > 1) {
            ll mid = (ok + ng) / 2;

            ll t = 1;
            rep(j, 3) {
                t *= sum[mid][j] - sum[i][j];
            }
            if(t > 0) ok = mid;
            else ng = mid;
        }

        ans += max(0LL, r - ok + 1);
    }

    cout << ans << endl;

    return 0;
}