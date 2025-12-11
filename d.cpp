#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000


int main(){
    int n;  cin >> n;
    vector<int> a(n+1), parent(2*n+2), cost(2*n+2);
    for(int i=1;i<=n;i++) cin >> a[i];

    for(int i=1;i<=n;i++){
        parent[2*i] = a[i];
        parent[2*i+1] = a[i];
        cost[2*i] = cost[a[i]]+1;
        cost[2*i+1] = cost[a[i]]+1;
    }
    for(int i=1;i<=2*n+1;i++){
        cout << cost[i] << endl;
    }

    return 0;
}