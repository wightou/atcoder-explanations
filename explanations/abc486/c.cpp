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

  int n, k;
  string s;
  cin >> n >> k >> s;

  //////////////// 出力変数定義 ////////////////

  int result = 0;

  //////////////////// 処理 ////////////////////

  // ランプを1つずつチェックする
  for (int i=0; i<n; i++) {

    // そこを点灯予定で、かつ「k個左のランプをつけたときについでにつける」ができない場合はそのランプ始まりで操作を1回行う
    if (s.at(i)=='o'&&(i<k||s.at(i-k)!='o')) result++;

  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}