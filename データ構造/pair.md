# pair
- 2つの値をペアで保持する型

```C++
#include <utility>
```

### 宣言・初期化
```C++
pair<string, int> p;

p = {"Apple", 22}; // {} で囲む

cout << p.first << endl; // Apple
cout << p.second << endl; // 22

auto [i, j] = p;

cout << i << endl; // Apple
cout << j << endl; // 22
```

### 応用
- 人のIDと得点を保持し、得点でソートする

```C++
vector<pair<int, int>> points;

sort(points.begin(), points.end(), [](const auto& a, const auto& b) {
    return a.second > b.second; // 得点の高い順
})
```