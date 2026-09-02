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
    vector<string> s(9);
    rep(i, 9) cin >> s[i];

    ll ans = 0;

    rep(i1, 9) {
        rep(j1, 9) {
            rep(i2, 9) {
                rep(j2, 9) {
                    if (i1 == i2 && j1 == j2) continue;
                    
                    if (s[i1][j1] == '#' && s[i2][j2] == '#') {
                        int di = i2 - i1;
                        int dj = j2 - j1;
                        
                        // 点1, 点2 から時計回りに90度回転させた点3, 点4を計算
                        int i3 = i2 + dj, j3 = j2 - di;
                        int i4 = i1 + dj, j4 = j1 - di;
                        
                        // 範囲内チェック
                        if (inside(i3, j3, 9, 9) && inside(i4, j4, 9, 9)) {
                            if (s[i3][j3] == '#' && s[i4][j4] == '#') {
                                ans++;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << ans / 4 << endl;
    return 0;
}