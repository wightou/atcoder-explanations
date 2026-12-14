#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

// ライブラリ https://github.com/wightou/library-public

constexpr int mod = 998244353;

// 繰り返し二乗法（剰余付き累乗）
// long long power_mod(long long a, long long p) : aのp乗をmodで割った余りを返す
// 計算量 : p>=0でO(log(p+1))、p<0でO(log mod)
// ※ modは2以上2^31.5未満の値を外部で定数または変数として定義すること
// ※ p<0はmodが素数かつaがmodと互いに素な場合のみ使用可能
long long power_mod(long long a, long long p) {
  a %= mod;
  if (a<0) a += mod;
  if (p<0) {
    assert(gcd(a,mod)==1);
    p = (p%(mod-1))+mod-1;
  }
  long long result = 1;
  long long b = a;
  while (p>0) {
    if (p&1LL) result = result*b%mod;
    b = b*b%mod;
    p >>= 1;
  }
  return result;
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
    a.at(i)--;
    b.at(i)--;
  }

  //////////////// 出力変数定義 ////////////////

  long long result = 0;

  //////////////////// 処理 ////////////////////

  // 各数の出た回数
  vector<int> counter(2*n,0);

  // 表裏になってる組み合わせ一覧
  set<pair<int,int>> st;

  // それらを作る
  for (int i=0; i<n; i++) {
    counter.at(a.at(i))++;
    counter.at(b.at(i))++;
    st.emplace(min(a.at(i),b.at(i)),max(a.at(i),b.at(i)));
  }

  // 各数について、少なくとも1つ表が出る確率を求める
  vector<long long> p(2*n,0);
  for (int i=0; i<2*n; i++) {
    if (counter.at(i)==0) continue;
    if (st.contains({i,i})) p.at(i) = 1;
    else p.at(i) = 1-power_mod(2,-counter.at(i));
  }

  // その総和の2乗でほとんどの項が正しく計算できる
  result = accumulate(p.begin(),p.end(),0LL)%mod;
  result *= result;
  result %= mod;

  // 正しく出ない項の補正その1
  // 同じもの同士の積の項つまり2乗の項は1乗でよい
  for (int i=0; i<2*n; i++) {
    if (counter.at(i)==0) continue;
    result += p.at(i)-p.at(i)*p.at(i);
    result %= mod;
  }

  // 正しく出ない項の補正その2
  // 異なるものの積の項は、表裏の関係にある場合、包除原理の最後の項（2種全部裏）が2回分ずつ余計に足されている
  for (auto [i,j] : st) {
    if (i==j) continue;
    result -= 2*(1-p.at(i))*(1-p.at(j));
    result %= mod;
  }
  
  // 負数対応
  if (result<0) result += mod;

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}