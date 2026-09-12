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

int f(int n) {
    int ans = 1;
    rep(i, n) {
        ans *= 10;
    }
    return ans;
}

int main(){
    string s; cin >> s;
    int n = s.size();

    vi prime;
    vb is_prime(1e7, true);
    is_prime[0] = false;
    is_prime[1] = false;

    for(int p = 2; p * p < 1e7; ++p) {
        if(!is_prime[p]) continue;

        for(int i = p * p; i < 1e7; i += p) {
            is_prime[i] = false;
        }
    }

    rep(i, 1e7) {
        if(is_prime[i]) {
            prime.push_back(i);
        }
    }

    int start = f(n-1);
    int last = f(n);

    rep(i, prime.size()) {
        if(prime[i] < start or last < prime[i]) continue;

        string t = to_string(prime[i]);

        bool ok = true;
        rep(k, n) {
            rep3(j, k+1, n) {
                if(s[k] == s[j]) {
                    if(t[k] != t[j]) {
                        ok = false;
                    }
                }else {
                    if(t[k] == t[j]) {
                        ok = false;
                    }
                }
            }
        }
        if(ok) {
            cout << t << endl;
            return 0;
        }

    }
    cout << -1 << endl;

    return 0;
}
