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

int main(){
    // タイル以外のマスを塗りつぶすのに、時間がかかる
    // 

    int n, q; cin >> n >> q;
    set<int> st;
    rep(i, n) st.insert(i);
    vector<pii> type(q);
    vector<char> ans(n, 'a');

    rep(i, q) {
        cin >> type[i].first >> type[i].second;
        int a = type[i].first;
        int b = type[i].second;

        if(a == 1) {
            if(st.count(b-1)) st.erase(b-1);
            else st.insert(b);
        }
    }

    reverse(all(type));

    rep(i, q) {
        int a = type[i].first;
        int b = type[i].second;

        if(a == 1) {
            if(st.count(b-1)) st.erase(b-1);
        }else if(a == 2) {
            for(int x : st) {
                ans[x] = char(b);
            }
            st.clear();
        }
    }

    rep(i, n) cout << ans[i];
    cout << endl;


    return 0;
}
