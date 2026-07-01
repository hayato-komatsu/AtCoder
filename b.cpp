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

int main(){
    int h, w; cin >> h >> w;
    vector<string> c(h);
    rep(i, h) cin >> c[i];

    set<int> row, col; // スキップする行と列のインデックス
    rep(i, h) {
        bool ok = true;
        rep(j, w) {
            if(c[i][j] == '#') ok = false;
        }
        if(ok) {
            rep(j, w) {
                c[i][j] = 'x';
            }
        }else {
            break;
        }
    }
    repr(i, h) {
        bool ok = true;
        rep(j, w) {
            if(c[i][j] == '#') ok = false;
        }
        if(ok) {
            rep(j, w) {
                c[i][j] = 'x';
            }
        }else {
            break;
        }
    }


    rep(i, w) {
        bool ok = true;
        rep(j, h) {
            if(c[j][i] == '#') ok = false;
        }
        if(ok) {
            rep(j, h) {
                c[j][i] = 'x';
            }
        }else {
            break;
        }
    }
    repr(i, w) {
        bool ok = true;
        rep(j, h) {
            if(c[j][i] == '#') ok = false;
        }
        if(ok) {
            rep(j, h) {
                c[j][i] = 'x';
            }
        }else {
            break;
        }
    }

    rep(i, h) {
        bool ok = false;
        rep(j, w) {
            if(c[i][j]=='x') {
                ok = true;
                continue;
            }else {
                cout << c[i][j];
            }
        }
        if(!ok) cout << endl;
    }





    return 0;
}