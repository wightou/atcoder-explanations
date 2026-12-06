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

  int a, b;
  cin >> a >> b;

  //////////////// 出力変数定義 ////////////////

  // -1で初期化しておく
  int result = -1;

  //////////////////// 処理 ////////////////////

  // B が 2A 以上の場合、不可能なので何もしないことで結果を初期値の -1 にする
  // B が 2A 未満なら、頑張れば満足度が B を超えるので、その回数をシミュレーションで求める
  if (2*a>b) {

    // 0で初期化しなおす
    result = 0;

    // いまのところの満足度合計
    double sum = 0.0;

    // 次に食べるパンの満足度
    double now = a*1.0;

    // 合計が B 未満である限り繰り返す
    // 小数による誤判定は今回は発生しない
    while (sum<b) {

      // パンを1枚食べる
      result++;
      sum += now;
      now /= 2.0;

    }

  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}