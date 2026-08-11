# iota（イオタ）関数
配列を連番で埋める便利な関数
```C++
vector<int> p(n);
iota(p.begin(), p.end(), 0); // p = {0, 1, 2, ..., n-1}
iota(p.begin(), p.end(), 1); // p = {1, 2, 3, ..., n-1}
```