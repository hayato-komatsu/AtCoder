# map
連想配列\
key と value をペアにして管理するデータ構造

### 特徴
* 常にソートされている：キーが常に昇順に自動で並べ替えられる。
* map の中身は赤黒木(あかくろぎ)という、平衡二分探索木の一種で構築されている。
	* 要素が追加・削除されるたびに自動で木を回転させ、左右のバランスを一定に保つ

### 計算量
データの挿入・検索・削除　全て $O(\log N)$

### 宣言
```C++
#include <map>
// 第一引数：key　第二引数：value
map<string, int> a; // keyの昇順になっている

map<string, int, greater<string>> a;  // keyの降順にもできる

// 2次元配列のように扱うことも可
map<int, vector<int>> mp;
```

### 要素の代入
```C++
mp["Komatsu"] = 1;
mp["Hayato"] = 2;
	
cout << mp["Komatsu"] << endl; // 1
```

### 要素の表示
```C++
for(auto [key, val] : mp){
	cout << val << endl;
}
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

### サイズ
```C++
cout << mp.size() << endl;
```