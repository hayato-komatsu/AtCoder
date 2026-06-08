#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
    ll n, x; cin >> n >> x;
    vector<vector<ll>> a(n);
    vector<ll> l(n);
    rep(i, n){
        cin >> l[i];
        rep(j, l[i]){
            ll tmp; cin >> tmp;
            a[i].push_back(tmp);
        }
    }

    

    return 0;
}