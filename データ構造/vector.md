# vector
- 要素をあとから追加できる可変長配列

### 宣言・初期化
```C++
#include <vector>

// 型とサイズを指定。最初は全て 0 が入っている
vector<int> v(n); 

// 中身を書いても良い
vector<int> v = {1, 2, 3, 4, 5}; 

// サイズ未指定の場合、何も入っていない
vector<string> v; 

// 行列も定義可能
vector<vector<int>> v(n, vector<int>(n));
vector<vector<int>> v(n, vector<int>(n, 99)); // 全成分 99 で初期化できる
vector<vector<vector<int>>> v(n, vector<vector<int>>(n, vector<int>(n, val)));
```

### 要素の追加
```C++
// 末尾に x を追加
v.emplace_back(x); 

// 末尾に x を追加（古いやり方）
v.push_back(x); 
```

### 要素へのアクセス
```C++
// 末尾の要素を表示
cout << v.back() << endl; 
```

### 要素の削除
```C++
// 末尾の要素を削除
v.pop_back();

// 添字 i の要素を削除
v.erase(a.begin() + i); 

// 全要素を削除
v.clear();
```

### 状況の確認
```C++
// サイズを x に変更
v.resize(x); 

cout << v.size() << endl; // x
```

### 便利関数
```C++
// 昇順に並び替える
sort(v.begin(), v.end()); 

// 降順に並び替える（2通り）
sort(v.rbegin(), v.rend());
sort(v.begin(), v.end(), greater<int>());

// 逆順にする
reverse(v.begin(), v.end());

// 最大値の取得
cout << *max_element(v.begin(), v.end()) << endl;

// 最小値の取得
cout << *min_element(v.begin(), v.end()) << endl;

// 好きな値、個数で上書き
v.assign(n, 2);

// 全ての要素を x に初期化
fill(v.begin(), v.end(), x);
```

### 巡回シフト
- 標準ライブラリ `<algorithm>` に含まれる `rotate` を使う
- `rotate(first, new_first, last)` 
    - `new_first` が先頭に来るように要素を左に回転させる

```C++
// 左に k 個巡回シフト
rotate(v.begin(), v.begin() + k, v.end());

// 右に k 個巡回シフト
rotate(v.rbegin(), v.rbegin() + k, v.rend());
// または
rotate(v.begin(), v.begin() + (v.size() - k), v.end());
```
