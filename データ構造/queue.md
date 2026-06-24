# queue
待ち行列（先入れ先出し）

### 宣言
```C++
#include <queue>

queue<int> q;
```

### 要素の追加・削除
```C++
// 要素の追加
q.push(10); // [10]
q.push(20); // [10, 20]
q.push(30); // [10, 20, 30]

// 要素を削除
q.pop(); // [20, 30]
```

### 要素の取得
```C++
// 先頭を取得
cout << q.front() << endl; // 20

// 末尾を取得
cout << q.back() << endl; // 30

// queueが空かどうかを判定
cout << q.empty() << endl;;   // 空ならtrue

// 要素を順番に取り出す
while (!q.empty()) {
    cout << q.front() << endl;
    q.pop();
}
```

### サイズ
```C++
// サイズを表示
cout << q.size() << endl;
```