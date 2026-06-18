# グリッド全探索

r (row) が縦
c (column) が横


### 4近傍を配列に持つ

### 範囲内判定
```C++
int H, W; // グリッドのサイズ

// 上下左右（または右下左上など、順序は自由）の差分を定義
const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

// ラムダ式で範囲内チェック関数を定義
auto is_inside = [&](int r, int c) {
    return 0 <= r && r < H && 0 <= c && c < W;
};

for (int i = 0; i < 4; ++i) {
    int nr = r + dr[i];
    int nc = c + dc[i];
    
    // 範囲外、または壁（'#'）ならスキップ
    if (!is_inside(nr, nc) || grid[nr][nc] == '#') continue;
    
    // 有効なマスに対する処理をここに書く（ネストが浅くなる！）
}
```