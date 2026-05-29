#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000


int main(){
    int n; cin >> n;
    double x = 0.5;
    int ans = 0;
    rep(i, n){
        double l; cin >> l;
        if(x>0){
            x -= l;
            if(x<0) ans++;
        }else{
            x+=l;
            if(x>0) ans++;
        }
    }
    cout << ans << endl;
    
    return 0;
}