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

  int n, m;
  cin >> n >> m;

  vector<int> a(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i);
  }

  vector<int> x(m), y(m);
  for (int i=0; i<m; i++) {
    cin >> x.at(i) >> y.at(i);
  }

  //////////////// 出力変数定義 ////////////////

  vector<int> result;

  //////////////////// 処理 ////////////////////

  // 開始時のメンバー
  set<int> st(a.begin(),a.end());

  // 順に、選手交代を反映していく
  for (int j=0; j<m; j++) {
    st.erase(x.at(j));
    st.emplace(y.at(j));
  }

  // 出力用に、vectorに変換
  result = vector(st.begin(),st.end());

  //////////////////// 出力 ////////////////////

  for (int i=0; i<ssize(result); i++) {
    cout << result.at(i);
    if (i!=ssize(result)-1) cout << ' ';
  }
  cout << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}