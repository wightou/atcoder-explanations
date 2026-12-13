#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr int INF = 1001001001;

// 転倒数（一般、ACL利用）
// 引数：長さNの数列a（値域の制約なし、重複可）
// 返り値：i<jかつa[i]>a[j]を満たす添字の組(i,j)の個数
// 計算量：O(N log N)、空間計算量：O(N)
// 要素の値、添字の順にソートし、添字をFenwick木で管理する
// 座標圧縮は不要
template<class T>
long long inversion(const vector<T>& a) {
  int n = ssize(a);
  long long result = 0;
  vector<pair<T,int>> vec(n);
  for (int i=0; i<n; i++) vec.at(i) = {a.at(i),i};
  sort(vec.begin(),vec.end());
  fenwick_tree<int> f(n);
  for (auto [_,i] : vec) {
    result += f.sum(i+1,n);
    f.add(i,1);
  }
  return result;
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
bool judge(long long n, vector<long long>& sum, long long k) {

  // 平均値がn未満になる組数がk以上であるかどうかを判定する関数

  // i番目からはi*nを引いておくことで、転倒数の問題にできる
  // 値が散らばりすぎているので、転置の転倒数を数える
  vector<long long> vec(ssize(sum));
  for (int i=0; i<ssize(sum); i++) {
    vec.at(i) = sum.at(i)-i*n;
  }
  return (inversion(vec)>=k);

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
  long long k;
  cin >> n >> k;

  vector<long long> a(n);
  for (int i=0; i<n; i++) {
    cin >> a.at(i);
  }

  //////////////// 出力変数定義 ////////////////

  int result = 0;

  //////////////////// 処理 ////////////////////

  // 累積和を作っておく
  vector<long long> sum(n+1,0);
  partial_sum(a.begin(),a.end(),sum.begin()+1);

  // 平均値がn未満になる組数がk以上であるかどうかを判定する二分探索
  // これで答えより1大きい数が出るはずなので、1引けば答え
  result = bin_search(INF,0,sum,k)-1;

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}