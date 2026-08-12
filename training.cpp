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
    int n; cin >> n;
    vi k(n);
    vvi a(n);
    rep(i, n) {
        cin >> k[i];
        vi tmp(k[i]);
        rep(j, k[i]) {
            cin >> tmp[j];
        }
        sort(all(tmp));
        a[i] = tmp;
    }

    double ans = -1.0;

    rep(i, n) {
        rep3(j, i+1, n) {
            double pro = 0;
            map<int, int> mp1, mp2;
            rep(p, k[i]) {
                mp1[a[i][p]] ++;
            }
            rep(q, k[j]) {
                mp2[a[j][q]] ++;
            }
            rep(p, k[i]) {
                pro += (double)(mp2[a[i][p]]) / (double)(k[i] * k[j]);
            }
            ans = max(ans, pro);
        }
    }

    cout << fixed << setprecision(10) << ans << endl;

    return 0;
}