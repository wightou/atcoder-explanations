#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr int INF = 1001001001;

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  //////////////////// 入力 ////////////////////

  int n, m;
  cin >> n >> m;

  vector<pair<int,int>> s(n), t(m);
  for (int i=0; i<n; i++) {
    cin >> s.at(i).first >> s.at(i).second;
  }
  for (int i=0; i<m; i++) {
    cin >> t.at(i).first >> t.at(i).second;
  }

  //////////////// 出力変数定義 ////////////////

  vector<pair<int,int>> result;

  //////////////////// 処理 ////////////////////

  // sとtそれぞれの上下左右の端を検出
  int su = INF;
  int sd = 0;
  int sl = INF;
  int sr = 0;
  for (auto [i,j] : s) {
    su = min(su,i);
    sd = max(sd,i);
    sl = min(sl,j);
    sr = max(sr,j);
  }
  int tu = INF;
  int td = 0;
  int tl = INF;
  int tr = 0;
  for (auto [i,j] : t) {
    tu = min(tu,i);
    td = max(td,i);
    tl = min(tl,j);
    tr = max(tr,j);
  }

  // tの情報を全部setにいれておく
  set<pair<int,int>> st(t.begin(),t.end());

  // 以下の2パターンのどちらかでできなければ不可能

  // 1回目はsとtの右上を揃え、2回目は左下を揃えるパターンで作れるかを確認
  {
    set<pair<int,int>> tmp;
    for (auto [i,j] : s) {
      tmp.emplace(i+tu-su,j+tr-sr);
      tmp.emplace(i+td-sd,j+tl-sl);
    }
    if (st==tmp) result = {{tu-su,tr-sr},{td-sd,tl-sl}};
  }

  // 1回目はsとtの左上を揃え、2回目は右下を揃えるパターンで作れるかを確認
  {
    set<pair<int,int>> tmp;
    for (auto [i,j] : s) {
      tmp.emplace(i+tu-su,j+tl-sl);
      tmp.emplace(i+td-sd,j+tr-sr);
    }
    if (st==tmp) result = {{tu-su,tl-sl},{td-sd,tr-sr}};
  }

  //////////////////// 出力 ////////////////////

  if (result.empty()) {
    cout << -1 << '\n';
  } else {
    cout << 2 << '\n';
    cout << result.at(0).first << " " << result.at(0).second << '\n';
    cout << result.at(1).first << " " << result.at(1).second << '\n';
  }

  //////////////////// 終了 ////////////////////

  return 0;

}