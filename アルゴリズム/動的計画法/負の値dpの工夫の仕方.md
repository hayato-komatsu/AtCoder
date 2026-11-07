- また今度ちゃんとまとめる

```C++
unordered_map<long long, long long> dp;
dp[0] = 0;

for (int x : items) {
    unordered_map<long long, long long> next_dp;
    for (const auto& [val, cost] : dp) {
        next_dp[val] = max(next_dp[val], cost);
        next_dp[val + x] = max(next_dp[val + x], cost + 1);
    }
    dp = move(next_dp);
    // std::move を使ってポインタ・内部バッファの付け替えのみでテーブルを更新します（コピーのオーバーヘッドを回避して $O(1)$ で更新）。
}
```
- `next_dp` より `ndp` を使おう

- `bitset` でも工夫できるらしい今度調べてみよう