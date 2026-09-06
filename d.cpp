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

int main(){
    ll n; cin >> n;
    vl a(n), b(n), w(n);

    ll suma = 0, sumb = 0, plus = 0, minus = 0;

    rep(i, n) cin >> a[i];
    rep(i, n) cin >> b[i];

    rep(i, n) {
        if(a[i] <= b[i]) {
            w[i] = 1;
            minus += b[i] - a[i]; // 負債
        }else {
            plus += a[i] - b[i]; // 挽回
        }
    }

    if(minus == 0 and plus > 0) {
        yes;
        return 0;
    }else if(plus == 0) {
        no;
        return 0;
    }

    ll ok = 1e18 + 1;
    ll ng = 0;

    while(abs(ok - ng) > 1) {
        ll mid = (ok + ng) / 2;

        if(minus < plus * mid) {
            ok = mid;
        }else {
            ng = mid;
        }

        if(ng > 1e18) {
            no;
            return 0;
        }
    }

    rep(i, n) {
        if(w[i] == 0) {
            cout << ok << " ";
        }else {
            cout << w[i] << " ";
        }
    }
    cout << endl;



    return 0;
}
