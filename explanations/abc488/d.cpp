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
  cin >> n;

  vector<int> p(n);
  for (int i=0; i<n; i++) {
    cin >> p.at(i);
    p.at(i)--;   //0-indexedにしておく
  }

  //////////////// 出力変数定義 ////////////////

  long long result = 0;

  //////////////////// 処理 ////////////////////

  // 作業用配列
  vector<int> q(n);

  // 2^k回移動した先を順に求めていき、18ループして2^18=262144回移動した先を求める
  for (int loop=0; loop<18; loop++) {
    for (int i=0; i<n; i++) {
      q.at(i) = p.at(p.at(i));
    }
    swap(p,q);
  }

  // 作れるペア数を求める
  vector<int> count(n,0);
  for (int i=0; i<n; i++) {
    result += count.at(p.at(i));
    count.at(p.at(i))++;
  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}