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

  int a, b;
  long long k;
  cin >> a >> b >> k;

  //////////////// 出力変数定義 ////////////////

  int result = -1;

  //////////////////// 処理 ////////////////////

  // まず、aが2か5の倍数なら、調べるまでもなく不可能
  if (a%2!=0&&a%5!=0) {

    // 2の倍数でも5の倍数でもないなら、最初に9をいくつ並べれば倍数になるかを確認
    // トーシェント関数を考えると、初めて倍数になる指数はa以下のはず
    // 10^nをaでわった余りが1になるかどうかで確認
    int pow_a = 1;
    {
      long long num = 10%a;
      while (num!=1) {
        pow_a++;
        num = num*10%a;
      }
    }

    // bも2の倍数でも5の倍数でもないなら、除外する処理が必要になる
    if (b%2!=0&&b%5!=0) {

      // 最初に9をいくつ並べれば倍数になるかを確認
      // 10^nをbでわった余りが1になるかどうかで確認
      int pow_b = 1;
      {
        long long num = 10%b;
        while (num!=1) {
          pow_b++;
          num = num*10%b;
        }
      }

      // aの倍数になるもの何個ごとにスキップが入るか
      int c = pow_b/gcd(pow_a,pow_b);

      // cが1だったら不可能なので結果を書き換えずこのまま終わる
      // cが2以上だったら除外分を処理する
      if (c!=1) {

        // aの倍数だがbの倍数でないのがk回とは、aの倍数何回目なのかを求める
        // それに初めてのaの倍数での桁数を掛けたものが9の個数
        long long q = (k-1)/(c-1);
        long long r = (k-1)%(c-1);
        long long num = (q*c+r+1)*pow_a;

        // 実際に9を並べたものを998244353で割った余りを答えに入れる
        result = power_mod(10,num);
        result--;
        if (result<0) result += mod;

      }

    } else {

      // bが2か5の倍数なら、除外の必要がないので9をk*pow_a個並べたのが答え
      result = power_mod(10,k*pow_a);
      result--;
      if (result<0) result += mod;

    }

  }

  //////////////////// 出力 ////////////////////

  cout << result << '\n';

  //////////////////// 終了 ////////////////////

  return 0;

}