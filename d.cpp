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

int main(){
    int n, q; cin >> n >> q;
    vi p(n);
    rep(i, n) cin >> p[i];

    vvi type(q);
    rep(i, q) {
        int number; cin >> number;
        if(number == 1) {
            int x, y; cin >> x >> y;
            type[i].push_back(number);
            type[i].push_back(x);
            type[i].push_back(y);
        }else if(number == 2) {
            type[i].push_back(number);
        }
    }
    int i = 0;
    while(i < q){
        if(type[i][0] == 1) {
            int x = type[i][1] - 1;
            int y = type[i][2] - 1;
            swap(p[x], p[y]);
            i ++;
        }else if(type[i][0] == 2) {
            if(i+1 < q and type[i+1][0] == 2) {
                i += 2;
                continue;
            }
            vi p_new(n);
            rep(j, n) {
                p_new[p[j]-1] = j + 1;
            }
            p = p_new;
            i++;
        }
    }
    rep(j, n) {
        cout << p[j] << " ";
    }cout << endl;

}