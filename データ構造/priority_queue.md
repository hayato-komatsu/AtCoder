# ヒープ(優先度付きキュー)
親ノードの値が、子ノードの値よりも常に大きい（または小さい）というルールを持った木構造
最大値や最小値を $O(1)$ という一瞬の速さで見つけることができる
また、データの追加、最大・最小値を取り除いて木を再構築したりする操作も $O(\log N)$ で行える
* 最大ヒープ：親ノードの値が、子ノードの値よりも常に大きいヒープ
* 最小ヒープ：親ノードの値が、子ノードの値よりも常に小さいヒープ

### 最大ヒープ
#### 例
```
        [ 9 ]          <-- 根（Root）: 常に全体の最大値
       /     \
    [ 8 ]    [ 6 ]     <-- 親(9) より、子(8, 6) の方が小さい
    /   \    /   \
  [7]   [3] [5]  [1]   <-- 親(8) より 子(7, 3) が小さく、親(6) より 子(5, 1) が小さい
```
常に最大値が一番上にくる

#### 実装
```C++
priority_queue<int> pq;

// 要素の追加: O(log N)
pq.push(3);
pq.push(5);
pq.push(1);

// 中身の確認と取り出し
while (!pq.empty()) {
    cout << pq.top() << " "; // 現在の最大値を確認: O(1)
    pq.pop();                // 最大値を削除してヒープを再構築: O(log N)
} // 1 3 5
```
### 最小ヒープ
#### 実装
```C++
priority_queue<int, vector<int>, greater<int>> pq;
```

### 最大ヒープの内部
```C++
class PriorityQueue {
private:
    std::vector<int> heap;

    // 下から上に向かってヒープ条件を満たすように入れ替える（挿入時に使用）
    void upHeap(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            // 親より自分が大きければ入れ替える
            if (heap[index] > heap[parent]) {
                std::swap(heap[index], heap[parent]);
                index = parent; // 視点を親に移動
            } else {
                break;
            }
        }
    }

    // 上から下に向かってヒープ条件を満たすように入れ替える（削除時に使用）
    void downHeap(int index) {
        int size = heap.size();
        while (2 * index + 1 < size) { // 左の子が存在する間まわる
            int left_child = 2 * index + 1;
            int right_child = 2 * index + 2;
            int max_child = left_child;

            // 右の子も存在し、かつ右の子の方が左の子より大きければ、比較対象を右にする
            if (right_child < size && heap[right_child] > heap[left_child]) {
                max_child = right_child;
            }

            // 子の最大値よりも自分の方が大きければ、ヒープ構造は完成
            if (heap[index] >= heap[max_child]) {
                break;
            }

            // 自分と大きい方の子を入れ替える
            std::swap(heap[index], heap[max_child]);
            index = max_child; // 視点を子に移動
        }
    }

public:
    // 要素の追加 O(log N)
    void push(int value) {
        heap.push_back(value);      // 末尾に追加して
        upHeap(heap.size() - 1);    // 正しい位置まで引っ張り上げる
    }

    // 最大値の削除 O(log N)
    void pop() {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }
        // 根（先頭）と末尾を入れ替えて、末尾を削除する
        heap[0] = heap.back();
        heap.pop_back();

        // 新しい根を正しい位置まで振り落とす
        if (!empty()) {
            downHeap(0);
        }
    }

    // 最大値の参照 O(1)
    int top() const {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }
        return heap[0]; // 常に配列の先頭が最大値
    }

    // キューが空か確認 O(1)
    bool empty() const {
        return heap.empty();
    }

    // 要素数の取得 O(1)
    size_t size() const {
        return heap.size();
    }
};
```