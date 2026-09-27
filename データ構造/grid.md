# grid
- 格子・マス目
- 2次元配列で表現される

```C++
int h, w; cin >> h >> w;
vector<vector<string>> grid(h);

for(int i=0;i<h;++i) cin >> grid[i];

// 4方向の移動用配列
int dy[] = {1, -1, 0, 0};
int dx[] = {0, 0, 1, -1};

// 今いる座標が (y, x) だとする
for (int d=0;d<4;++d) {
    int ny = y + dy[d];
    int nx = x + dx[d];

    // グリッドの範囲内（0以上、h、w未満）に収まっているかチェック
    if (ny >= 0 && ny < H && nx >= 0 && nx < W) {
        // ここに移動先の処理を書く
    }
}
```