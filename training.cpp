#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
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

struct UnionFind { // UnionFind
    vector<int> par, siz;

    UnionFind(int n) : par(n, -1), siz(n, 1) {}

    // 根を求める
    int root(int x) {
        if (par[x] == -1) return x;
        return par[x] = root(par[x]); // 経路圧縮
    }

    // x と y が同じグループに属するかどうか (根が一致するかどうか)
    bool issame(int x, int y) {
        return root(x) == root(y);
    }

    // x を含むグループと y を含むグループを併合する
    bool unite(int x, int y) {
        int rx = root(x), ry = root(y);
        if (rx == ry) return false; // すでに同じグループ
        // union by size
        if (siz[rx] < siz[ry]) swap(rx, ry);
        par[ry] = rx;
        siz[rx] += siz[ry];
        return true;
    }
};

int main() {
    ll n; cin >> n;
    vi p(n);
    rep(i, n) cin >> p[i];

    vl big(n), small(n);

    rep3(i, 1, n-1) {
        if(p[i-1] < p[i] and p[i] > p[i+1]) big[i] = big[i-1] + 1;
        else big[i] = big[i-1];

        if(p[i-1] > p[i] and p[i] < p[i+1]) small[i] = small[i-1] + 1;
        else small[i] = small[i-1];
    }
    big[n-1] = big[n-2] + 1;
    small[n-1] = small[n-2] + 1;

    ll ans = 0;
    rep(left, n) {
        if(p[left] >= p[left + 1]) break;

        auto it = upper_bound(all(big), big[left] + 1);
        int rb = it - big.begin() - 1;
        auto it = upper_bound(all(small), small[left] + 1);
        int rs = it - small.begin() - 1;

        int len = min(rb, rs) - left;
        if(left < 4) break;

        if(big[right-1]-big[left] == 1 and small[right-1]-small[left] == 1){
            ans ++;
        }
    }

    cout << ans << endl;

    return 0;
}