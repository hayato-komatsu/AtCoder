# 競プロ用テンプレート

#### C++の標準機能を全部まとめて読み込む
```C++
#include <bits/stdc++.h>
```

#### AtCoderが公式に提供している便利なライブラリを読み込む
```C++
#include <atcoder/all>
```

#### 省略系
```C++
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;
using vl = vector<ll>;
using vvl = vector<vl>;
using vb = vector<bool>;
using vvb = vector<vb>;
```

#### `for`文を短縮するマクロ
```C++
#define rep(i,n) for(int i=0;i<(n);i++)
#define rep3(i, m, n) for (int i = (int)(m); i < (int)(n); ++i)
#define repr(i, n) for (int i = (int)(n) - 1; i >= 0; --i)
```

#### `sort`の短縮
```C++
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
```

#### `yes` `no` 出力の短縮
```C++
#define yes cout << "Yes" << endl
#define no cout << "No" << endl
```

#### 無限大を定義する
```C++
#define INF 1010000000
```
