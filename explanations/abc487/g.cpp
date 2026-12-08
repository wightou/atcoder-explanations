#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr long long INF = 1001001001001001001LL;

// 高速ゼータ・メビウス変換
// 以下で、N=ssize(a)、a[S]はbit集合Sに対応する値とする
// void fast_zeta_mobius(vector<T>& a, T(*op)(const T&,const T&), bool superset) : aを破壊的に変換する
// 計算量 : O(N log(N+1))、追加領域O(1)（演算・代入・交換をO(1)とする）
// ※ Nは2の累乗かつ1<=N<=2^30とする
// ※ superset=false（デフォルト）で部分集合方向、trueで上位集合方向の変換を行う
// ※ op(a,b)の第1引数は更新先、第2引数は更新元とする
// ※ opはゼータ変換では結合律・交換律を満たす二項演算とする（単位元は不要、デフォルトは加算）
// ※ 加算によるゼータ変換後は、a-bを返す二項演算を渡し、同じsupersetを指定してメビウス変換すれば元に戻る
// ※ 一般の可換群でも、op(a,b)にaとbの逆元の群演算を渡せば逆変換できる（逆演算がない場合は逆変換不可）
template<class T>
T op(const T& a, const T& b) {
  return a+b;
}
template<class T>
void fast_zeta_mobius(vector<T>& a, T(*op)(const T&,const T&) = op<T>, bool superset = false) {
  int n = 0;
  while ((1<<n)<ssize(a)) n++;
  assert((1<<n)==ssize(a));
  if (superset) reverse(a.begin(),a.end());
  for (int i=0; i<n; i++) {
    for (int j=0; j<(1<<n); j++) {
      if (j&(1<<i)) a[j] = op(a[j],a[j-(1<<i)]);
    }
  }
  if (superset) reverse(a.begin(),a.end());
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
bool judge(long long mid, vector<long long> l, vector<long long> sum_b) {

  // 判定関数を書く

  // 各集合に対応するAの公倍数である個数を求める
  // 包除原理のために、偶数個に対応するところを符号反転する
  vector<long long> a(ssize(l));
  for (int i=1; i<ssize(l); i++) {
    a.at(i) = mid/l.at(i);
    if (popcount((unsigned)i)%2==0) a.at(i) *= -1; 
  }

  // ゼータ変換で、積集合の個数（の符号付き）から和集合の個数に直す
  fast_zeta_mobius(a);

  // 用意できる個数が1つでも必要個数未満ならfalse
  for (int i=1; i<ssize(l); i++) {
    if (a.at(i)<sum_b.at(i)) return false;
  }

  // 全部クリアしたらtrue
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

  //////////////////// 入力 ////////////////////

  int n;
  cin >> n;

  vector<int> a(n), b(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i) >> b.at(i);
  }

  //////////////// 出力変数定義 ////////////////

  long long result = 0;

  //////////////////// 処理 ////////////////////

  // 各集合をbitで表現して、それぞれ、aの最小公倍数と、bの和を求めておく
  vector<long long> l(1<<n,1);
  vector<long long> sum_b(1<<n,0);
  for (int i=0; i<n; i++) {
    for (int j=0; j<(1<<i); j++) {
      int g = gcd(l.at(j),a.at(i));
      if (INF/a.at(i)<l.at(j)/g) l.at(j+(1<<i)) = INF;
      else l.at(j+(1<<i)) = l.at(j)/g*a.at(i);
      sum_b.at(j+(1<<i)) = sum_b.at(j)+b.at(i);
    }
  }

  // 各集合で「いずれかの倍数である物の数」がbの和以上であるか、という条件で二分探索する
  result = bin_search(INF,0LL,l,sum_b);

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}