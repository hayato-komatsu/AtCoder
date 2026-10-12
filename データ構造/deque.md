# deque（デック）

- 双方向キュー
- 先頭からも末尾からも、自由に出し入れできる
- ランダムアクセス可能

### 宣言
```C++
#include <deque>
deque<int> dq;
```

### 要素の追加・削除
```C++
// 要素の追加
dq.push_back(10);  // 末尾に追加 -> [10]
dq.push_back(20);  // 末尾に追加 -> [10, 20]
dq.push_front(5);  // 先頭に追加 -> [5, 10, 20]

// 要素を削除
dq.pop_front();    // 先頭を削除 -> [10, 20]
dq.pop_back();     // 末尾を削除 -> [10]
```

### 要素の取得
```C++
// 先頭を取得
cout << dq.front() << endl;

// 末尾を取得
cout << dq.back() << endl;

// ランダムアクセス
cout << dq[1] << endl;

// queueが空かどうかを判定
cout << dq.empty() << endl;;   // 空ならtrue
```

### サイズ
```C++
// サイズを表示
cout << dq.size() << endl;
```