#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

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

    int n, m;
    cin >> n >> m;

    vector<int> u(m), v(m);
    vector<int> w(m);
    for (int i=0; i<m; i++) {
      cin >> u.at(i) >> v.at(i) >> w.at(i);
      u.at(i)--;
      v.at(i)--;
    }

    //////////////// 出力変数定義 ////////////////

    long long result = 0;

    //////////////////// 処理 ////////////////////

    // 辺リストを有向辺にして、重みが小さい順に取り出せるようにしておく
    priority_queue<tuple<int,int,int>,vector<tuple<int,int,int>>,greater<tuple<int,int,int>>> que;
    for (int j=0; j<m; j++) {
      que.emplace(w.at(j),u.at(j),v.at(j));
      que.emplace(w.at(j),v.at(j),u.at(j));
    }

    // DPテーブル
    // dp[i]は、いまのところの、そこを終着点とする合法な歩道の最大の重み合計値
    vector<long long> dp(n,0);

    // 辺リストが空になるまでやる
    while (!que.empty()) {

      // 作業用vector
      vector<pair<int,long long>> tmp;

      // 残りの辺での最小重みを取得
      int time = get<0>(que.top());

      // その重みである辺全てについて一気に作業をする
      while (!que.empty()&&time==get<0>(que.top())) {
        
        // 辺の情報を取り出す
        auto [weight,from,to] = que.top();
        que.pop();

        // DPテーブルの更新予定に追加する（まだ反映しない）
        tmp.emplace_back(to,dp.at(from)+weight);

      }

      // DPテーブルへの反映を一気に行う
      for (auto [to,weight] : tmp) {
        dp.at(to) = max(dp.at(to),weight);
      }

    }

    // 終着点はどこでもいいので、テーブル内の最大値が答え
    result = *max_element(dp.begin(),dp.end());

    //////////////////// 出力 ////////////////////

    cout << result << '\n';

  }

  /////////////////// 後処理 ///////////////////



  //////////////////// 終了 ////////////////////

  return 0;

}