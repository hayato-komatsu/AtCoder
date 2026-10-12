# set
- 重複を許さない順序付き集合
- 重複する要素は自動で削除され、昇順に並べられる。
- 内部構造が赤黒木となっているので、データの挿入・検索・削除が全て $O(\log n)$ で行える。

### 宣言
```C++
#include <set>
set<int> st = {1, 2, 3, 4, 5};

// 降順にしたい場合
set<int, greater<int>> st;
```

### 要素の追加・削除
```C++
// x を追加
st.insert(x); 

// x を削除
st.erase(x);

// 要素全消し
st.clear();
```

### 要素の表示
```C++
// st の全要素を表示
for(int x : st){
	cout << x << endl;
}
```

### ある要素を含んでいるかどうかの判定
```C++
// st が x を含んでいるかどうかを判定する関数
// find 以外はバージョンによっては使えないことがある。
if(st.contains(x)){
	cout << "Yes" << endl;
}
if(st.count(x)){
    cout << "Yes" << endl;
}
if(st.find(x) != st.end()){
	cout << "Yes" << endl;
}
```

### その他の機能
```C++
set<int> st2(st.begin(), st.end()); // st2 に st をコピー

// 最大値の表示
cout << *st.rbegin() << endl;

// 最小値の表示
cout << *st.begin() << endl;

// 二分探索
int target;
auto it = st.lower_bound(target);
```

