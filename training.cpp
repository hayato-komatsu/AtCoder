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
    ll n; cin >> n;

    ll Max = 1e6 + 1;
    vb is_prime(Max, true);
    is_prime[0] = false;
    is_prime[1] = false;

    for(int p = 2; p * p <= Max; ++p) {
        if(!is_prime[p]) continue;

        for(int i = p * p; i < Max; i += p) {
            is_prime[i] = false;
        }
    }

    vl primes;
    rep(p, Max) {
        if(is_prime[p]) {
            primes.push_back(p);
        }
    }

    ll ans = 0;
    int l = 0;
    int r = primes.size() - 1;

    while(l < r) {
        ll mul = primes[l] * primes[r] * primes[r] * primes[r];
        if(mul <= n) {
            ans += r - l;
            l ++;
        }else {
            r --;
        }
    }

    cout << ans << endl;

    return 0;
}