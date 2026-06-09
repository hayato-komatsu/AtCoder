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
int n, q; cin >> n >> q;
    multiset<int> ms;
    
    // 最初、ボールの番号に対応する「書かれている数 A_i」を保持したいので、
    // 配列（vector）に一度保存しておきます。
    vi a(n + 1); // 1-indexed に合わせるために n+1 確保
    rep3(i, 1, n + 1) {
        cin >> a[i];
        ms.insert(a[i]); // multiset には「書かれている整数」を入れる
    }

    rep(i, q) {
        int k; cin >> k;
        vi b(k);
        
        // 1. K個のボールを「すべて」取り出す
        rep(j, k){
            cin >> b[j]; // ボールの番号（1〜N）
            
            // ボール b[j] に書かれている数字は a[b[j]]
            auto it = ms.find(a[b[j]]);
            if(it != ms.end()){
                ms.erase(it); // 袋から取り出す
            }
        }

        // 2. 「すべて取り出し終わった後」に最小値を出力する
        cout << *ms.begin() << "\n"; // endl より \n の方が競プロでは高速

        // 3. 取り出した K 個のボールを「すべて」袋に戻す
        // 変数名は i や j と被らないように m などにする
        rep(m, k) {
            ms.insert(a[b[m]]);
        }
    }}