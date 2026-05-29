#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
    int n, x; cin >> n;
    vector<int> a(n);

    rep(i, n){
        cin >> a[i];
    }
    cin >> x;
    cout << a[x-1] << endl;

    return 0;
}