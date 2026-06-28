# tuple

* 型の異なる3つ以上の値を1つにまとめることができる構造
* pair型の拡張

### 特徴

### 計算量

### 宣言
```C++
#include <tuple>

// 型を明示的に指定して作成
tuple<int, double, string> t1(10, 3.14, "Hello");

// make_tuple で型推論させて作成（おすすめ）
auto t2 = make_tuple(20, 6.28, "World");
```

### 要素の代入
```C++
get<0>(t1) = 5;    // (15, 3.14, "Hello")
get<1>(t1) = 1.41; // (15, 1.41, "Hello")
get<2>(t1) = "Hi"; // (15, 3.14, "Hi")
```

### 要素の表示
```C++
cout << get<0>(t1) << endl;
```

### 要素の探索
```C++
if(mp.contains(key)) { // C++20以降
	// キーが含まれている場合の処理
}
if(mp.count(key)) { // C++17以前
	// キーが含まれている場合の処理
}
```

### 要素の削除
```C++
mp["apple"] = 100;
mp["banana"] = 200;

// "apple" の組を消す
mp.erase("apple"); 

// 存在しないキーを指定してもエラーにはならず、0が返るだけ
mp.erase("orange");
```