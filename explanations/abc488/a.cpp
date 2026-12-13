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

  // 文字列を3つ用意し、入力を受け取る
  string s, t, u;
  cin >> s >> t >> u;

  //////////////// 出力変数定義 ////////////////

  // "Yes"で初期化しておくことで、"No"のときに書き換えるだけでいいようにしておく
  string result = "Yes";

  //////////////////// 処理 ////////////////////

  // 1文字目がsの中にいない場合、作れない
  if (u.at(0)!=s.at(0)&&u.at(0)!=s.at(1)) result = "No";

  // 2文字目がtの中にいない場合、作れない
  if (u.at(1)!=t.at(0)&&u.at(1)!=t.at(1)) result = "No";

  // それ以外は作れる（何もしないでいい）

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}