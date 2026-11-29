#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr long long INF = 1001001001001001001LL;

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  //////////////////// 入力 ////////////////////

  int n;
  cin >> n;

  vector<int> l(n), p(n);
  for (int i=0; i<n; i++) {
    cin >> l.at(i) >> p.at(i);
  }

  //////////////// 出力変数定義 ////////////////

  long long result = -1;

  //////////////////// 処理 ////////////////////

  // DPテーブル
  // dp[j]は、今レベルjになっているために必要な最小消費体力（0はダミー）
  vector<long long> dp(n+1,INF);
  dp.at(1) = 0;

  // モンスターを1体ずつ見る、ただし最後の1体だけはまだ見ない
  for (int i=0; i<n-1; i++) {

    // レベルがl.at(i)以上i+1以下だったら、そのモンスターを倒す選択を反映
    // 同じモンスターを複数倒さないように、後ろから更新する
    for (int j=i+1; j>=l.at(i); j--) {
      dp.at(j+1) = min(dp.at(j+1),dp.at(j)+p.at(i));
    }

  }

  // 1体を残した段階で、最後のモンスターのレベルと同等になっている最小体力に、最後のモンスター分を足せば答え
  if (l.at(n-1)<=n) result = dp.at(l.at(n-1))+p.at(n-1);

  // INF（からさらに加算）が入っていたら、倒せないということなので答えは-1
  if (result>=INF) result = -1;

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}