#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
    string s; cin >> s;
    int count = 0;
    rep(i, (int)s.size()) {
        if(s[i]=='E') count++;
    }
    if(count > (int)s.size()/2) cout << "East" << endl;
    else cout << "West" << endl;
    return 0;
}