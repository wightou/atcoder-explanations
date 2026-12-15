#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr int mod = 998244353;

// 最近接分数（Stern-Brocot木）
// 引数：分母の上限n（n>0）、基準値arg（正の実数を表す）、等号を許すかallow_equal（デフォルトtrue）
// argの型：
//   pair<long long,long long>：有理数（分子、分母ともに正、約分不要）
//   long long：平方根の中身（正整数）
//   long double：有限の正の実数（格納されている値そのものを基準値とする）
// fraction_nearestの返り値：上下両側の最近接既約分数{{左の分子,左の分母},{右の分子,右の分母}}
// fraction_closestの返り値：絶対誤差が最小の既約分数{分子,分母}（同距離の場合は小さい方）
// allow_equalがtrueの場合、基準値と一致する分数が存在すればその分数を返す（fraction_nearestでは両側に返す）
// allow_equalがfalseの場合、基準値との一致を許さない
// fraction_nearestは、その他の型についても対応する比較関数compを定義することで利用可能
// comp(p,q,arg)はp/qが基準値より小さい場合は負、等しい場合は0、大きい場合は正を返す
// ※ 上下両側の最近接分数の分子・分母はすべてlong longの範囲に収まること
// 計算量：基準値をXとしてO(log(n+1)+log(X+1))（compがO(1)の場合）
// 空間計算量：O(1)
// ※ GCC等の拡張整数型__int128を利用
// ※ long double版は二進浮動小数点数の有効精度が63bit以上で、fmalが正しく丸められる環境を前提とする
// ※ fraction_closestのlong double版は距離の比較時に丸め誤差が発生するため、厳密な最近接性を保証しない
int comp(__int128 p, __int128 q, const pair<long long,long long>& x) {
  assert(0<=p&&p<=LLONG_MAX);
  assert(0<q&&q<=LLONG_MAX);
  assert(x.second>0);
  __int128 diff = p*x.second-q*x.first;
  if (diff==0) return 0;
  if (diff>0) return 1;
  return -1;
}
int comp(__int128 p, __int128 q, long long x) {
  assert(0<=p&&p<=LLONG_MAX);
  assert(0<q&&q<=LLONG_MAX);
  assert(x>=0);
  __int128 a = p*p;
  __int128 b = (__int128)x*q;
  if (b>a/q) return -1;
  if (a==b*q) return 0;
  return 1;
}
int comp(__int128 p, __int128 q, long double x) {
  assert(0<=p&&p<=LLONG_MAX);
  assert(0<q&&q<=LLONG_MAX);
  assert(isfinite(x));
  long double diff = fmal(-x,q,p);
  if (diff==0) return 0;
  if (diff>0) return 1;
  return -1;
}
template<class Arg>
pair<pair<long long,long long>,pair<long long,long long>> fraction_nearest(long long n, const Arg& arg, bool allow_equal = true) {
  assert(n>0);
  assert(comp(0,1,arg)<0);
  __int128 e = 0, f = 1, g = 1, h = 0;
  while (true) {
    __int128 p = e+g;
    __int128 q = f+h;
    if (q>n) return {{e,f},{g,h}};
    assert(p<=LLONG_MAX);
    int c = comp(p,q,arg);
    if (c==0) {
      if (allow_equal) return {{p,q},{p,q}};
      else {
        __int128 kl = (n-f)/q;
        __int128 kr = (n-h)/q;
        assert(e+kl*p<=LLONG_MAX);
        assert(g+kr*p<=LLONG_MAX);
        return {{e+kl*p,f+kl*q},{g+kr*p,h+kr*q}};
      }
    }
    if (c>0) {
      __int128 k = 1;
      bool flag = true;
      while (k>0) {
        if (g+k*e<=LLONG_MAX&&h+k*f<=n&&comp(g+k*e,h+k*f,arg)>0) {g = g+k*e; h = h+k*f;} else  flag = false;
        if (flag) k <<= 1; else k >>= 1;
      }
    } else {
      __int128 k = 1;
      bool flag = true;
      while (k>0) {
        if (e+k*g<=LLONG_MAX&&f+k*h<=n&&comp(e+k*g,f+k*h,arg)<0) {e = e+k*g; f = f+k*h;} else  flag = false;
        if (flag) k <<= 1; else k >>= 1;
      }
    }
  }
}
pair<long long,long long> fraction_closest(long long n, const pair<long long,long long>& x, bool allow_equal = true) {
  pair<pair<long long,long long>,pair<long long,long long>> f = fraction_nearest(n,x,allow_equal);
  auto [a,b] = x;
  auto [p,q] = f.first;
  auto [s,t] = f.second;
  __int128 dl = (__int128)a*q-(__int128)b*p;
  __int128 dr = (__int128)b*s-(__int128)a*t;
  if (dl*t<=dr*q) return f.first;
  return f.second;
}
pair<long long,long long> fraction_closest(long long n, long long x, bool allow_equal = true) {
  pair<pair<long long,long long>,pair<long long,long long>> f = fraction_nearest(n,x,allow_equal);
  if (f.first==f.second) return f.first;
  auto [p,q] = f.first;
  auto [s,t] = f.second;
  if ((__int128)s*q-(__int128)p*t>1) return f.first;
  __int128 a = (__int128)p*s;
  __int128 b = (__int128)x*q;
  if (b>a/t) return f.second;
  return f.first;
}
pair<long long,long long> fraction_closest(long long n, long double x, bool allow_equal = true) {
  pair<pair<long long,long long>,pair<long long,long long>> f = fraction_nearest(n,x,allow_equal);
  if (f.first==f.second) return f.first;
  auto [p,q] = f.first;
  auto [s,t] = f.second;
  long double dl = fmal(x,q,-p);
  long double dr = fmal(-x,t,s);
  if (dl*t<=dr*q) return f.first;
  return f.second;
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
    long long a;
    cin >> n >> a;

    //////////////// 出力変数定義 ////////////////

    long long result = 0;

    //////////////////// 処理 ////////////////////

    // 分母がN以下の最近接分数を求める
    auto [p,_] = fraction_nearest(n,a);

    // 整数部分を分離し、先に合計する
    long long q = p.first/p.second;
    p.first -= q*p.second;
    result = 1LL*n*(n+1)/2%mod*q%mod;

    // 小数部分をfloor_sumで合計する
    result += floor_sum(n,p.second,p.first,p.first);
    result %= mod;

    //////////////////// 出力 ////////////////////

    cout << result << '\n';

  }

  /////////////////// 後処理 ///////////////////



  //////////////////// 終了 ////////////////////

  return 0;

}