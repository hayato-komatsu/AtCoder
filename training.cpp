#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vvvl = vector<vvl>;
using vb = vector<bool>;
using vvb = vector<vb>;
using vs = vector<string>;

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
const int dr[] = {-1, 1, 0, 0, -1, 1, 1, -1};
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

struct state {
    ll r;
    ll c;
    ll dir;
};

int main() {
    ll h, w; cin >> h >> w;
    ll rs, cs, rt, ct;
    cin >> rs >> cs >> rt >> ct;
    rs --; cs --; rt --; ct --;
    vs s(h);
    rep(i, h) cin >> s[i];

    vvvl dist(h+5, vvl(w+5, vl(4, INF)));
    deque<state> dq;

    rep(i, 4) {
        dist[rs][cs][i] = 0;
        dq.push_back({rs, cs, i});
    }

    while(!dq.empty()) {
        auto v = dq.front();
        dq.pop_front();

        ll r = v.r;
        ll c = v.c;
        ll dir = v.dir;

        rep(i, 4) {
            ll nr = r + dr[i];
            ll nc = c + dc[i];

            if(!inside(nr, nc, h, w)) continue;
            if(s[nr][nc] == '#') continue;

            ll cost;
            if(dir == i) cost = 0;
            else cost = 1;

            if(dist[nr][nc][i] > dist[r][c][dir] + cost) {
                dist[nr][nc][i] = dist[r][c][dir] + cost;

                if(cost == 0) dq.push_front({nr, nc, i});
                else dq.push_back({nr, nc, i});
            }
        }
    }
    ll ans = INF;
    rep(i, 4) ans = min(ans, dist[rt][ct][i]);

    cout << ans << endl;

    return 0;
}