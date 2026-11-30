#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr long long INF = 1001001001001001001LL;

// 元の数+border未満の範囲、かつ操作数がmを超えない範囲で可能な限り種類を増やした場合を調べる
// 返り値は、余った操作回数（足りない場合は適当な負の数）、できた数の種類数（足りない場合は適当な数）
pair<long long,long long> calc(long long border, long long m, const vector<pair<int,long long>>& sections) {
  long long count = 0;
  for (auto [num,boost] : sections) {
    if (boost>=border) continue;
    long long tmp = min(boost+num,border);
    count += tmp-boost;
    m -= (tmp+boost-1)*(tmp-boost)/2;
    if (m<0) break;
  }
  return {m,count};
}

// 二分探索
// T bin_search<judge>(T inside, T outside, Args&&... args) : 条件を満たす側の境界値を返す
// 計算量：O(log(探索範囲の広さ)×判定1回の計算量)
// ※ insideは条件を満たし、outsideは条件を満たさず、abs(inside-outside)がオーバーフローしないこと
// ※ insideとoutsideの間では判定結果が単調であること（大小関係はどちら向きでもよい）
// ※ insideとoutside自身は判定しないため、範囲外の番兵値も指定可能
// ※ judgeは第1引数に探索位置を受け取り、boolに変換可能な値を返す関数とする
// ※ args...はそのままjudgeの第2引数以降に渡す
// ※ 実数探索に使う場合は終了幅を変更する
bool judge(long long mid, long long m, const vector<pair<int,long long>>& sections) {
  auto [k,_] = calc(mid,m,sections);
  if (k<0) return false;
  return true;
}
template<auto judge = judge, class T, class... Args>
T bin_search(T inside, T outside, Args&&... args) {
  while (abs(inside-outside)>1) {
    T mid = inside+(outside-inside)/2;
    if (judge(mid,args...)) {
      inside = mid;
    } else {
      outside = mid;
    }
  }
  return inside;
}

/////////////////// メイン ///////////////////

int main () {

  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  /////////////////// 前入力 ///////////////////

  int q;
  cin >> q;

  /////////////////// 前処理 ///////////////////



  /////////////////// ループ ///////////////////

  for (int loop=0; loop<q; loop++) {

    //////////////////// 入力 ////////////////////

    int n;
    long long m;
    cin >> n >> m;

    vector<int> a(n), b(n);
    for (int i=0; i<n; i++) {
      cin >> a.at(i) >> b.at(i);
    }

    //////////////// 出力変数定義 ////////////////

    long long result = 0;

    //////////////////// 処理 ////////////////////

    // aの昇順にデータを並べ替える（後ろから使う）
    deque<tuple<int,int>> que;
    for (int i=0; i<n; i++) que.emplace_back(a.at(i),b.at(i));
    sort(que.begin(),que.end());

    // 分割（後述）した区間の「個数、操作回数の底上げ分」
    vector<pair<int,long long>> sections;

    // 担当済の範囲の降順データ
    vector<pair<long long,long long>> tmp(1,{INF,INF});

    // 操作数が小さくなるもの優先で貪欲に割り当てたとき、各値が担当する区間に分割
    while (!que.empty()) {

      // aの値が大きい順に、1つ取り出す
      auto [start,num] = que.back();
      que.pop_back();

      // バッティングがなかった場合の担当区間
      long long l = start;
      long long r = start + num;

      // 区間長に残りがある限りループ
      while (l<r) {

        if (r<=tmp.back().first) {

          // 既存区間にバッティングしないなら、それをそのまま区間として採用して終了
          sections.emplace_back(r-l,l-start);
          tmp.emplace_back(start,r);
          break;

        } else {

          // 既存区間にバッティングする場合、その手前までをまず区間化する
          if (tmp.back().first-l>0) sections.emplace_back(tmp.back().first-l,l-start);

          // 残った区間をバッティング区間の向こう側に送る
          l = tmp.back().second;
          r += tmp.back().second-tmp.back().first;

          // バッティングした区間の方は飲み込まれるので消す
          tmp.pop_back();

        }
      }
    }

    // 二分探索で、m回を超えなくて済む「1つの数の操作回数上限」の上限を探す（border未満がOK）
    long long border = bin_search(0LL,1LL<<50,m,sections);

    // その上限未満で貪欲に作った場合の、残り操作回数と作れる個数
    auto [remain,count] = calc(border,m,sections);
    result += count;
    
    // 残り操作回数で、上限そのもので一部できる可能性があるのを処理
    for (auto [num,boost] : sections) {
      if (remain>=border&&boost<=border&&border<boost+num) {
        result++;
        remain -= border;
      }
    }

    //////////////////// 出力 ////////////////////

    cout << result << '\n';

  }

  /////////////////// 後処理 ///////////////////



  //////////////////// 終了 ////////////////////

  return 0;

}