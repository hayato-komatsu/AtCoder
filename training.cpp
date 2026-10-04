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

int main() {
    int n; cin >> n;
    map<string, vs> g;
    map<string, ll> indeg;
    vs s(n), t(n);
    set<string> st;

    rep(i, n) {
        cin >> s[i] >> t[i];
        g[s[i]].push_back(t[i]);
        indeg[t[i]] ++;
        st.insert(s[i]);
        st.insert(t[i]);
    }

    queue<string> que;
    for(string str : st) {
        if(indeg[str] == 0) que.push(str);
    }

    ll ans = 0;
    while(!que.empty()) {
        string v = que.front();
        que.pop();
        ans ++;

        for(string next_v : g[v]) {
            indeg[next_v] --;
            if(indeg[next_v] == 0) {
                que.push(next_v);
            }
        }
    }

    if(ans == st.size()) {
        yes;
    }else {
        no;
    }


    return 0;
}