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
    ll n, s, l; cin >> n >> s >> l;
    s--;
    vl a(n-1), left, right;

    rep(i, n-1) cin >> a[i];

    rep3(i, s, n-1) right.push_back(a[i]);
    repr(i, s) left.push_back(a[i]);

    int n_right = right.size();
    int n_left  = left.size();

    rep(i, n_right - 1) right[i+1] += right[i];
    rep(i, n_left - 1)  left[i+1] += left[i];

    int idx_r = 0;
    int idx_l = 0;

    int ans = 1;
    ll dist = 0;

    while(1) {
        if(dist + right[idx_r] < l) {
            
        }
        if(right[idx_r] + left[idx_l] * 2 < l) {

        }
        if(max(right[idx_r] + left[idx_l] * 2, right[idx_r] * 2 + left[idx_l]) < l)
    }
    ll ans  = 1;

    rep(i, n_right) {
        dist += right[i];
        if(dist > l) {

        }
    }





    rep3(i, s, n-1) {
        sum[i + s] += sum[i + s - 1] + a[i + s];
    }
    for(int i = 1; i < s; ++i) {
        sum[s - i] += sum[s - i + 1] + a[s - i];
    }

    rep(i, n-1) cout << sum[i] << " ";
    cout << endl;

    int ans = 0;

    while(1) {

    }

}