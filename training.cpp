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
    int h, w, k; cin >> h >> w >> k;
    vector<string> s(h);
    rep(i, h) cin >> s[i];

    vvi dist(h, vi(w, -1));
    queue<pii> que;

    set<int> str, stc;

    rep(i, h) {
        rep(j, w) {
            if(s[i][j] == '#') {
                str.insert(i);
                stc.insert(j);
            }
        }
    }

    rep(i, h) {
        rep(j, w) {
            if(!str.count(i) and !stc.count(j)) {
                dist[i][j] = 0;
                que.push({i, j});
            }
        }
    }

    while(!que.empty()) {
        auto [r, c] = que.front();
        que.pop();

        rep(i, 4) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if(!inside(nr, nc, h, w)) continue;
            if(s[nr][nc] == '#') continue;
            if(dist[nr][nc] != -1) continue;

            dist[nr][nc] = dist[r][c] + 1;
            que.push({nr, nc});
        }
    }

    // 3. 距離が k 以下の空マスの数をカウント
    ll ans = 0;
    rep(i, h) {
        rep(j, w) {
            if(dist[i][j] != -1 && dist[i][j] <= k) {
                ans++;
            }
        }
    }

    cout << ans << "\n";


    return 0;
}