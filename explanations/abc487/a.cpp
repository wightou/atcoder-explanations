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

  // 整数を2つ用意し、入力を受け取る
  int a, b;
  cin >> a >> b;

  //////////////// 出力変数定義 ////////////////

  // 'B' で初期化しておくことで、答えが 'A' だったときに変えるだけでよくする
  char result = 'B';

  //////////////////// 処理 ////////////////////

  // 2.54*A が B より大きければ答えは 'A'
  // 小数での判定を避けるため、254*A が 100*B より大きいかどうかで判定する
  if (254*a>100*b) result = 'A';

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}