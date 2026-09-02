# `auto`
- 変数の型を自動で決めることができる機能
- 変数を宣言するとき　`int x = 10;` や `string s = "Komatsu";`　と必ず型を書く。
- しかし、`auto` を使うことで、右辺のデータを見てコンパイラが自動で型を判断してくれる。
```C++
auto a = 10;         // int 型とみなされる
auto b = 3.14;       // double 型とみなされる
auto c = "Komatsu";  // 文字列型とみなされる
```

### auto のメリット
1. 長い型名を書かなくてよくなる
```C++
set<int> st = {1, 2, 3};

// 普通に書くと長い
for (set<int>::iterator it = st.begin(); it != st.end(); ++it) { ... }

// auto を使えば一瞬
for (auto it = st.begin(); it != st.end(); ++it) { ... }
```
2. 構造化束縛
```C++
pair<int, int> p = {3, 5};
auto [y, x] = p; // y に 3、x に 5 が自動で入る
```
3. ラムダ式の引数
```C++
sort(cv.begin(), cv.end(), [](const auto& a, const auto& b) {
    return a.second > b.second;
});
```