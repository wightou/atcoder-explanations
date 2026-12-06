#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

// 幅優先探索（簡易版）
// 以下で、graphは隣接リスト、startsは始点群、nは頂点数
// vector<int> bfs(const vector<vector<int>>& graph, const vector<int>& starts) : 各頂点への最短距離を返す、O(N+M)
// ※ 到達できない頂点の距離は-1
// ※ startsに同じ頂点を複数回指定することはできない
vector<int> bfs(const vector<vector<int>>& graph, const vector<int>& starts) {
  int n = ssize(graph);
  vector<int> distances(n,-1);
  deque<int> que;
  for (int v : starts) {
    assert(v>=0);
    assert(v<n);
    assert(distances[v]==-1);
    distances[v] = 0;
    que.emplace_back(v);
  }
  while (!que.empty()) {
    for (int v : graph[que.front()]) {
      if (distances[v]==-1) {
        distances[v] = distances[que.front()]+1;
        que.emplace_back(v);
      }
    }
    que.pop_front();
  }
  return distances;
}

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  //////////////////// 入力 ////////////////////

  int n;
  cin >> n;

  vector<vector<int>> a(n,vector<int>(n));
  for (int i=0; i<n; i++) {
    for (int j=0; j<n; j++) {
      cin >> a.at(i).at(j);
    }
  }

  //////////////// 出力変数定義 ////////////////

  int result = -1;

  //////////////////// 処理 ////////////////////

  // 隣接リストを作る
  vector<vector<int>> graph(n*n);

  // 縦横の偶奇が一致しているマスだけ見る
  for (int i=0; i<n; i++) {
    for (int j=i%2; j<n; j+=2) {

      // 下のマスの値が小さい場合、そことは往復できる
      if (i<n-1&&a.at(i).at(j)>a.at(i+1).at(j)) {
        graph.at(i*n+j).emplace_back(i*n+j+n);
        graph.at(i*n+j+n).emplace_back(i*n+j);
      }

      // 上のマスの値が小さい場合、そことは往復できる
      if (i>0&&a.at(i).at(j)>a.at(i-1).at(j)) {
        graph.at(i*n+j).emplace_back(i*n+j-n);
        graph.at(i*n+j-n).emplace_back(i*n+j);
      }

      // 右のマスの値が小さい場合、そことは往復できる
      if (j<n-1&&a.at(i).at(j)>a.at(i).at(j+1)) {
        graph.at(i*n+j).emplace_back(i*n+j+1);
        graph.at(i*n+j+1).emplace_back(i*n+j);
      }

      // 左のマスの値が小さい場合、そことは往復できる
      if (j>0&&a.at(i).at(j)>a.at(i).at(j-1)) {
        graph.at(i*n+j).emplace_back(i*n+j-1);
        graph.at(i*n+j-1).emplace_back(i*n+j);
      }

    }
  }

  // 左上スタートで幅優先探索
  vector<int> dist = bfs(graph,{0});

  // 右下にちゃんと値が入っていたら、それ+1が答え、
  // -1（不可能）が入っていたらそのまま-1が答え
  result = dist.back();
  if (result!=-1) result++;

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}