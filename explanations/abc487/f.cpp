#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr long long INF = 1001001001001001001LL;

// 幅優先探索（詳細版）
// 以下で、graphは隣接リスト、startsは始点群、nは頂点数
// tuple<vector<int>,vector<int>,vector<vector<int>>,vector<int>> bfs(const vector<vector<int>>& graph, const vector<int>& starts) : 最短距離、親一覧、子一覧、探索順序を返す、O(N+M)
// ※ 到達できない頂点の距離と親は-1
// ※ 始点の親は-1、子一覧はBFS探索木の辺のみを含む
// ※ 探索順序は到達可能な頂点のみを含み、BFS探索木では親が子より先に現れる
// ※ startsに同じ頂点を複数回指定することはできない
tuple<vector<int>,vector<int>,vector<vector<int>>,vector<int>> bfs(const vector<vector<int>>& graph, const vector<int>& starts) {
  int n = ssize(graph);
  vector<int> distances(n,-1);
  vector<int> parents(n,-1);
  vector<vector<int>> children(n);
  vector<int> order;
  deque<int> que;
  for (int v : starts) {
    assert(v>=0);
    assert(v<n);
    assert(distances[v]==-1);
    distances[v] = 0;
    que.emplace_back(v);
    order.emplace_back(v);
  }
  while (!que.empty()) {
    for (int v : graph[que.front()]) {
      if (distances[v]==-1) {
        distances[v] = distances[que.front()]+1;
        que.emplace_back(v);
        order.emplace_back(v);
        parents[v] = que.front();
        children[que.front()].emplace_back(v);
      }
    }
    que.pop_front();
  }
  return {distances,parents,children,order};
}

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  //////////////////// 入力 ////////////////////

  int n, k;
  cin >> n >> k;

  int m = n-1;
  vector<int> u(m), v(m);
  vector<vector<int>> graph(n);
  for (int i=0; i<m; i++) {
    cin >> u.at(i) >> v.at(i);
    u.at(i)--;
    v.at(i)--;
    graph.at(u.at(i)).emplace_back(v.at(i));
    graph.at(v.at(i)).emplace_back(u.at(i));
  }

  vector<int> c(n);
  for (int i=0; i<n; i++) {
    cin >> c.at(i);
  }

  //////////////// 出力変数定義 ////////////////

  long long result = 0;

  //////////////////// 処理 ////////////////////

  // 根付き木にして、トポロジカルソートを逆順にしておく
  auto [distances,parents,children,order] = bfs(graph,{0});
  reverse(order.begin(),order.end());

  // 各頂点の根側を黒にする場合、白にするよりどれだけ余計にコストがかかるか
  vector<long long> diff(n,INF);

  // 葉側から順に見ていく
  for (int i : order) {

    // 根側を黒くする場合の最小値と、白でいい場合の最小値
    long long black = INF;
    long long white = INF;

    // 自分の葉側の辺それぞれの、そこを葉側頂点で対応してもらう追加コストを列挙しソートする
    vector<long long> vec;
    for (int j : children.at(i)) {
      vec.emplace_back(diff.at(j));
    }
    sort(vec.begin(),vec.end());

    // 葉側で対応してもらう追加コストの合計
    long long sum = 0;

    // 「追加コストが安い方からいくつかを葉側で対応してもらい、残りを自分が担当」の最小コストを調査する
    for (int j=0; ; j++) {
      black = min(black,sum+1LL*c.at(i)*((ssize(vec)-j+k)/k));
      white = min(white,sum+1LL*c.at(i)*((ssize(vec)-j+k-1)/k));
      if (j==ssize(vec)) break;
      sum += vec.at(j);
    }

    // 白でいい分を結果に足してしまい、黒にする場合の追加コストをdiffに登録する
    result += white;
    diff.at(i) = black-white;

  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}