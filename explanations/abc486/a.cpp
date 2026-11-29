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

  // 整数と文字列を用意し、入力を受け取る
  int n;
  string s;
  cin >> n >> s;

  //////////////// 出力変数定義 ////////////////

  // 答えを入れておくvectorを用意
  vector<string> result(n);

  //////////////////// 処理 ////////////////////

  // 前から1文字ずつ見ていくループ
  for (int i=0; i<n; i++) {

    // もしAだったら、結果のi番目はAlpha
    if (s.at(i)=='A') result.at(i) = "Alpha";

    // そうではなく、もしBだったら、結果のi番目はBravo
    else if (s.at(i)=='B') result.at(i) = "Bravo";

    // そうではなく、もしCだったら、結果のi番目はCharlie（もしCだったら、の判定はなくてもよい）
    else if (s.at(i)=='C') result.at(i) = "Charlie";

  }

  //////////////////// 出力 ////////////////////

  // スペース区切りで出力する
  for (int i=0; i<ssize(result); i++) {
    cout << result.at(i);
    if (i!=ssize(result)-1) cout << ' ';
  }
  cout << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}