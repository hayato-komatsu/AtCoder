# stack
- 後入れ先出し

```C++
#include <stack>
```

### 宣言
```C++
stack st;
```

### 要素の追加・削除
```C++
// 要素の追加
st.push(10); // [10]
st.push(20); // [10, 20]
st.push(30); // [10, 20, 30]  <- 30が一番上（最新）

// 要素を削除（一番上の要素が消える）
st.pop(); // [10, 20]
```

### 要素の取得
```C++
// 一番上（最新の要素）を取得
cout << st.top() << endl; // 20

// stackが空かどうかを判定
cout << st.empty() << endl;   // 空ならtrue

// 要素を順番に取り出す（追加した逆順、つまり最新のものから順に出てくる）
while (!st.empty()) {
cout << st.top() << endl;
st.pop();
}
```

### サイズ
// サイズを表示
cout << st.size() << endl;