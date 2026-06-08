# 注意事項
* **変数の表記**：`j1`, `j2`ではなく`j_1`, `j_2`とすること。単なる文字列としての誤認を防ぐため。
* **TLE対策**：計算回数が$10^{10}$を超えると確実にTLEとなる。ループのネスト（3重→2重、2重→1重）を減らし、計算量を落とす工夫を徹底する。
* **演算の工夫**：割り算は誤差や例外の原因となるため、極力「掛け算」の形に変形して評価する。

# 競プロ用テンプレート
C++の標準機能を全部まとめて読み込む
```C++
#include <bits/stdc++.h>
```
AtCoderが公式に提供している便利なライブラリを読み込む
```C++
#include <atcoder/all>
```
`long long`を`ll`に省略
```C++
using ll = long long;
```
`for`文を短縮するマクロ
```C++
#define rep(i,n) for(int i=0;i<(n);i++)
```
無限大を定義する
```C++
#define INF 1010000000
```


# 思考のコツ
##### 式・命題を変形
問題文の式・命題を変形することで、実装が楽になる場合がある。

【例】
* $j-i=A[i]+A[j]$という与式を変形して$j-A[j]=i+A[i]$とすることで、文字を統一できる
* 「$A_i \ne -1 \to P_i = A_i$」を「$A_i = -1 \cup P_i = A_i$」とする（$A\to B \Leftrightarrow \bar{A} \cup B$）

# アルゴリズム

##### 全探索
* ありうる全てのパターン（経路・状態）を調べる手法
* 探索済みか否かの区別が必須。配列（seen / visited）や、グリッド上の書き換え（# や x）を行い、重複探索を防ぐ
* 実装は容易だが、計算量が爆発しやすいため、TLEの筆頭候補となる。
	* 制約を見て全探索が不可能な場合、計算オーダーを下げるアルゴリズムへの転換を即座に考えること。

##### 累積和
* 配列の先頭からの値をあらかじめ足し合わせた「累積和」を作成しておくことで、計算量を削減する工夫
* この前処理を行っておけば、ある区間の合計値を求めたい場合に、ループを回して計算する必要がなくなり、累積和同士の引き算のみ（定数時間）で値を導出できるようになる

##### 貪欲法
* 後先のことを考えず、その場その場で一番良さそうな選択をし続ける方法
* 例：87円を、できるだけ少ない枚数の硬貨（1円, 5円, 10円, 50円, 100円, 500円）で支払う
	* とにかく、その瞬間に使える一番高い硬貨を使う
	1. 残り87円 $\to$ 50円玉を使う（残り37円）
	2. 残り37円 $\to$ 10円玉を使う（残り27円）
	3. 残り27円 $\to$ 10円玉を使う（残り17円）
	4. 残り17円 $\to$ 10円玉を使う（残り7円）
	5. 残り 7円 $\to$ 5円玉を使う（残り2円）
	6. 残り 2円 $\to$ 1円玉を使う（残り1円）
	7. 残り 1円 $\to$ 1円玉を使う（残り0円）


#####


#####


# データ構造
## れい
## 宣言・初期化
## 要素の追加
## 要素へのアクセス・更新
## 全探索
## 要素の削除
## 状況の確認
## 便利関数


## vector
要素をあとから追加できる可変長配列。
```C++
#include <vector>
```
##### 宣言・初期化
```C++
// 型とサイズを指定。最初は全て 0 が入っている。
vector<int> v(n); 

// 中身を書いても良い。
vector<int> v = {1, 2, 3, 4, 5}; 

// サイズ未指定の場合、何も入っていない。
vector<string> v; 

// 二次元ベクトルも定義可能。
vector<vector<int>> v(n, vector<int>(n));
```

##### 要素の追加
```C++
// 末尾に x を追加
v.emplace_back(x); 

// 末尾に x を追加（古いやり方）
v.push_back(x); 

```

##### 要素へのアクセス・更新
```C++
// 末尾の要素を表示
cout << v.back() << endl; 
```

##### 全探索
```C++
// 全要素の表示
for(int i=0;i<v.size();i++){
	cout << v[i] << endl;
}
```

##### 要素の削除
```C++
// 末尾の要素を削除
v.pop_back();

// 添字 i の要素を削除
v.erase(a.begin() + i); 
```

##### 状況の確認
```C++
// サイズを x に変更
v.resize(x); 

cout << v.size() << endl; // x
```

##### 便利関数
```C++
// 昇順に並び替える
sort(v.begin(), v.end()); 

// 降順に並び替える（2通り）
sort(v.rbegin(), v.rend());
sort(v.begin(), v.end(), greater<int>());

// 最大値の取得
cout << *max_element(v.begin(), v.end()) << endl;

// 最小値の取得
cout << *min_element(v.begin(), v.end()) << endl;
```


## set
* 重複を許さない順序付き集合
	* 重複する要素は自動で削除され、昇順に並べられる。

```C++
#include <set>
```

##### 宣言
```C++
set<int> st = {1, 2, 3, 4, 5};
```

##### 要素の追加・削除
```C++
// x を追加
st.insert(x); 

// x を削除
st.erase(x);

// 要素全消し
st.clear();

// emplace
```
   
##### 要素の表示
```C++
// st の全要素を表示
for(int x:st){
	cout << x << endl;
}
```

##### ある要素を含んでいるかどうかの判定
```C++
// st が x を含んでいるかどうかを判定する関数
// find 以外はバージョンによっては使えないことがある。
if(st.contains(x)){ // contains
	cout << "Yes" << endl;
}
if(st2.count(x)){  // count
    cout << "Yes" << endl;
}
if(st2.find(x) != st.end()){ // find
	cout << "Yes" << endl;
}
```
   
##### setのコピー
```C++
set<int> st2(st.begin(), st.end()); // st2 に st をコピー
```

## map
* 連想配列
	* 要素数に対する対数オーダーでの高速な検索能力
	* 内部で要素がソート状態で保持される
```C++
#include <map>
```

##### 宣言
```C++
// 第一引数：key　第二引数：value
map<string, int> a; // keyの昇順になっている

map<string, int, greater<int>> a;  // keyの降順にもできる

// 2次元配列のように扱うことも可
map<int, vector<int>> mp;
```

##### 要素の代入
```C++
mp["Komatsu"] = 1;
mp["Hayato"] = 2;
	
cout << mp["Komatsu"] << endl; // 1
```

##### 要素の表示
```C++
for(auto [key, val] : mp){
	cout << val << endl;
}
```

## stack
* 後入れ先出し
```C++
#include <stack>
```

##### 宣言
```C++
stack<int> sk;
```

##### 要素の追加・削除
```C++
// x を push
sk.push(x);

// x を pop
sk.pop;
```

##### 要素の取得
```C++
// top の値を取得
cout << sk.top() << endl;
```

## queue
待ち行列（先入れ先出し）
```C++
#include <queue>
```

##### 宣言
```C++
queue<int> q;
```

##### 要素の追加・削除
```C++
// 要素の追加
q.push(10); // [10]
q.push(20); // [10, 20]
q.push(30); // [10, 20, 30]

// 要素を削除
q.pop(); // [20, 30]
```

##### 要素の取得
```C++
// 先頭を取得
cout << q.front() << endl; // 20

// 末尾を取得
cout << q.back() << endl; // 30

// queueが空かどうかを判定
cout << q.empty() << endl;;   // 空ならtrue

// 要素を順番に取り出す
while (!q.empty()) {
    cout << "先頭: " << q.front() << endl;
    q.pop();
}
```
	
##### サイズ
```C++
// サイズを表示
cout << q.size() << endl;
```

## priority_queue

* 優先度付きキュー（ヒープ）

```C++
#include <vector>
```

##### 宣言
```C++
priority_queue<int, vector<int>, greater<int>> que;
```

##### 要素の追加・削除
```C++
// 要素の追加
que.push(x);

// 最初値の取り出し（削除）
que.pop();
```

##### 要素の取得
```C++
// 最小値の取得
cout << que.top() << endl;
```

##### サイズ
```C++
// サイズを表示
cout << que.size() << endl;
```



## pair
* 2つの値をセットする型

##### 応用
人のIDと得点を保持し、得点でソートする
```C++
vector<pair<int, int>> points;

sort(points.begin(), points.end(), [](const auto& a, const auto& b)
{return a.second > b.second;} // 得点の高井淳
)
```

## grid
* 格子状のマス目
	* 2次元配列で表現される
	* `vector<vector<int>> grid(h, vector<int>(w))`
* グリッドに関する問題は全探索で解けることがほとんど

## star
* 1つの頂点から、他の全ての頂点に1本ずつ辺が出ている木

## リングバッファ（Circular Buffer）
* 終点と始がつながっている、輪っか状のデータ構造
* 容量が決まっていて、一杯になると古いデータから順に上書きしていく箱
* ドライブレコーダーなどに使われる

##### 仕組み
1. データを書き込んでいく（1, 2, 3...）。
2. 最後まで到達する。
3. 次のデータは、また「先頭」に戻って書き込む。
	* このとき、そこに古いデータ（1）があれば、それを上書きして消してしまう。

##### 実装
* 実際に「円形のメモリ」があるわけではなく、直線の配列を使って、「割り算の余り（%）」 で円を表現する
```C++
vector<int> buffer(5); // サイズ 5 のリングバッファ
int head = 0; // 書き込む場所

void push(int value) {
    buffer[head] = value;
    
    // 次の書き込み位置を決める
    // 5 で割った余りを使うことで、4 の次が勝手に 0 になる
    head = (head + 1) % 5; 
}
```

# 文法

## 入出力
入力はチェーンにできる
```C++
int n, k;
string s;
cin >> n >> k >> s;
```

## 文字列
```C++
#include <string>
```

##### 宣言
```C++
// 型　変数名
string s;
```

##### 要素の追加
```C++
// 末尾にxを追加
s.push_back('x');
s += x;

// 末尾の文字を表示
cout << s.back() << endl;
```

##### 並び替え
```C++
// 昇順
sort(s.begin(), s.end());

// 降順
sort(s.begin(), s.end(), greater<int>());
sort(s.rbegin(), s.rend());

// 逆にする
reverse(s.begin(), s.end());

// i 文字目と j 文字目を入れ替える
swap(s[i-1], s[j-1])
```

##### サイズ
```C++
cout << s.size() << endl;
```

##### 変換
```C++
int num;
// i 番目を数値に変換する
num = (int)(s[i] - '0');

// string を int に変換
num = stoi(s); // sto + int

// string を double に変換
stod(s); // sto + double

// float なら stof, long なら stol

// int を string に変換
to_string(num);
```

##### その他の操作
```C++
// 文字 'x' を n 個連結
s = string(n, x)

// インデックス i を開始位置とし、長さ l の部分文字列を抽出する
s = s.substr(i, l)

// 文字が空かどうかを判定
cout << enpty(s) << endl; // false

// 辞書順で文字列の次の順列を求める
s = "abcdef"
cout << next_permutation(s.begin(), s.end()); << endl; // abcdfe

// 部分文字列を含むかどうか
if(s.find(t) != string::npos) {
	cout << "Yes\n";
}
```



## 便利な文法
* `iota`（イオタ）関数
	* 配列を連番で埋める便利な関数
	```C++
	vector<int> p(n);
	iota(p.begin(), p.end(), 1);
	```


# 数学
## 共通区間の長さの公式
2つの区間$[l_1, r_1]$と$[l_2, r_2]$の共通区間の長さは
$$
\max(0, \min(r1, r2) - \max(l1, l2))
$$

##