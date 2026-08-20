# cmath

### 円周率
$\pi = \arccos (-1.0)$ であることを利用する。
```C++
double pi = acos(-1.0);
```

### $\log$
* `log(x)` : 自然対数
* `log10(x)` : 常用対数
* `log2(x)` : $2$ を底とする対数

### 切り上げ
* `ceil(x)` : `x` を切り上げ

### 逆三角関数
- `atan` : アークタンジェント

### 点の距離
- 点の距離を計算してくれる関数 `hypot`

$$
\text{hypot} (x, y) = \sqrt{x^2 + y^2}
\text{hypot} (x, y, z) = \sqrt{x^2 + y^2 + z^2}
$$

```C++
double dist = std::hypot(x, y);
```
