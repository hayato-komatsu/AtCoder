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

#define rep(i,n) for(int i=0;i<(n);++i)
#define rep3(i, m, n) for (int i = (int)(m); i < (int)(n); ++i)
#define repr(i, n) for (int i = (int)(n) - 1; i >= 0; --i)

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define yes cout << "Yes" << endl
#define no cout << "No" << endl

#define INF 1010000000

struct UnionFind {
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
    int n, x; cin >> n >> x;
    vi a(n), b(n);
    rep(i, n) cin >> a[i] >> b[i];
    vb dp(x+1);
    dp[0] = true;
    rep(i, n) {
        rep(j, x+1) {
            if(dp[j]==true){
                if(j+a[i]<=x) dp[j+a[i]] = true;
                if(j+b[i]<=x) dp[j+b[i]] = true;
            }
        }
    }
    if(dp[x]) yes;
    else no;
}