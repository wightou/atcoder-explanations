#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  //////////////////// 入力 ////////////////////

  int n;
  string s;
  cin >> n >> s;

  //////////////// 出力変数定義 ////////////////

  int result = n;

  //////////////////// 処理 ////////////////////

  // 全体の'1'の個数を数える
  int k = 0;
  for (int i=0; i<n; i++) if (s.at(i)=='1') k++;

  // 最初k個の'0'の個数を数える
  int count = 0;
  for (int i=0; i<k; i++) if (s.at(i)=='0') count++;

  // sliding window法で、隣接k個に含まれる'0'の個数の最小値を求める
  for (int i=0; ; i++) {
    result = min(result,count);
    if (i+k==n) break;
    count += s.at(i)-s.at(i+k);   // ちょっとテクい変形をしているが、'0'の個数の更新
  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}