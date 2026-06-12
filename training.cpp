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

vector<string> f(int n, int k, vector<string> s) {
    vector<string> ans;
    string t;
    if(k)
    rep(i, n) {
        t = s[i];
        ans.push_back(t + f(n, k-1, s));
    }
}

int main() {
    int n, k, x; cin >> n >> k >> x;
    vector<string> s(n), t;
    rep(i, n) cin >> s[i];

    rep(i, )
}