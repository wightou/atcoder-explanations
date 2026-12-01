#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr int INF = 1001001001;

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  /////////////////// 前入力 ///////////////////

  int q;
  cin >> q;

  /////////////////// 前処理 ///////////////////



  /////////////////// ループ ///////////////////

  for (int loop=0; loop<q; loop++) {

    //////////////////// 入力 ////////////////////

    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int i=0; i<n; i++) {
      cin >> a.at(i) >> b.at(i);
      a.at(i)--;
      b.at(i)--;
    }

    //////////////// 出力変数定義 ////////////////

    int result = 0;

    //////////////////// 処理 ////////////////////

    // 各頂点が何回辺の終点になったか数える
    vector<int> counters(n,0);

    // 最小費用流を求めるネットワーク
    // 追加頂点5つ、nがソース、n+1がシンク、n+2が第二ソース、n+3が第二シンク、n+4が仮シンク、
    mcf_graph<int,int> g(n+5);

    // ソースから第二ソース、第二シンクからシンクへの辺
    g.add_edge(n,n+2,INF,0);
    g.add_edge(n+3,n+1,INF,0);

    // もとのグラフ分を構築、ついでに終点集計
    for (int i=0; i<n; i++) {
      counters.at(a.at(i))++;
      g.add_edge(i,a.at(i),INF,1);
      counters.at(b.at(i))++;
      g.add_edge(i,b.at(i),INF,1);
    }

    // 最低1流す分に相当する辺
    for (int i=0; i<n; i++) {
      g.add_edge(n+2,i,counters.at(i),1);
      g.add_edge(i,n+3,2,0);
    }

    // ソースから頂点0、各頂点から仮シンクを経てシンクへ
    g.add_edge(n,0,1,0);
    for (int i=0; i<n; i++) {
      g.add_edge(i,n+4,1,0);
    }
    g.add_edge(n+4,n+1,1,0);

    // 流す
    result = g.flow(n,n+1).second;

    // 全部最低1流すのに失敗していたら、答えは-1
    auto e = g.edges();
    if (e.at(0).flow!=2*n) result = -1;
    if (e.at(1).flow!=2*n) result = -1;

    // そもそも全体が弱連結でない場合も、独立ループを回収しに行けないので-1
    dsu d(n);
    for (int i=0; i<n; i++) {
      d.merge(i,a.at(i));
      d.merge(i,b.at(i));
    }
    if (d.size(0)!=n) result = -1; 


    //////////////////// 出力 ////////////////////

    cout << result << '\n';

  }

  /////////////////// 後処理 ///////////////////



  //////////////////// 終了 ////////////////////

  return 0;

}