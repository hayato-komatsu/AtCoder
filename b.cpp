#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
    string s, t = ""; cin >> s;
    rep(i, 100000) t += "oxx";

    if(t.find(s) != string::npos){
        cout << "Yes" << endl;
    }else{
        cout << "No" << endl;
    }

    return 0;
}