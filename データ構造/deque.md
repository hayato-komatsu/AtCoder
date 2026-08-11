# deque

- 双方向キュー
- キューの進化版。先頭からも末尾からも、自由に出し入れできる。
- デック

### 宣言
```C++
#include <deque>
deque<int> q;
```

### 要素の追加・削除
```C++
// 要素の追加
de.push_back(10);  // 末尾に追加 -> [10]
de.push_back(20);  // 末尾に追加 -> [10, 20]
de.push_front(5);  // 先頭に追加 -> [5, 10, 20]

// 要素を削除
de.pop_front();    // 先頭を削除 -> [10, 20]
de.pop_back();     // 末尾を削除 -> [10]
```

### 要素の取得
```C++
// 先頭を取得
cout << de.front() << endl;

// 末尾を取得
cout << de.back() << endl;

// ランダムアクセス
cout << de[1] << endl;

// queueが空かどうかを判定
cout << de.empty() << endl;;   // 空ならtrue
```

### サイズ
```C++
// サイズを表示
cout << de.size() << endl;
```