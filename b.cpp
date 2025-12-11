#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
    int h, w; cin >> h >> w;

    vector<string> s(h);
    rep(i, h) cin >> s[i];
    
    rep(i, h){
        rep(j, w){
            if(s[i][j] == '.') break;
            int count = 0;
            if(s[i-1][j] == '#' and i != 0) count++;
            if(s[i+1][j] == '#' and i != h-1) count++;
            if(s[i][j-1] == '#' and j != 0) count++;
            if(s[i][j+1] == '#' and j != w-1) count++;
            if(count!=2 and count != 4){
                cout << "No" << endl;
                return 0;
            }
        }
    }
    cout << "Yes" << endl;
    
    return 0;
}