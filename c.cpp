#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000


int main(){
    ll n; cin >> n;

    ll ans = 0;
    for(ll a=1;a*a*a<=n;a++) {
        for(ll b=a;a*b*b<=n;b++) {
            ans += (n/(a*b))-b+1;
        }
    }

    cout << ans << endl;

    return 0;
}