#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i,n) for(int i=0;i<(n);i++)
#define INF 1010000000

int main(){
   int n, l, r; cin >> n >> l >> r;
   string s; cin >> s;
   s = s.substr(l-1, r-l+1);

   for(char c:s){
      if(c=='x'){
         cout << "No" << endl;
         return 0;
      }
   }cout << "Yes" << endl;

   return 0;
}