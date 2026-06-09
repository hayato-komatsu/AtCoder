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
int main() {
    int n; cin >> n;
    vector<string> s(n);
    int len_max = -1;
    rep(i, n){
        cin >> s[i];
        len_max = max(len_max, (int)s[i].size());
    }
    rep(i, n) {
        int x = (len_max-(int)s[i].size())/2;
        string y = string(x, '.');
        cout << y << s[i] << y << endl;
    }


}