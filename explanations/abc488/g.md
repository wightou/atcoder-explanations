---
contest: ABC488
problem: G
problem_title: "Simple Math ?"
problem_title_ja: "ただの数学？"
problem_url: https://atcoder.jp/contests/abc488/tasks/abc488_g
submission_url: https://atcoder.jp/contests/abc488/submissions/81506794
tags:
  - 考察問題
  - Farey数列
  - floor sum
  - 剰余類環
tag_note: B問題以下レベルの内容は省略。
---

## 考え方

タイトル通り、ただの数学。
とはいえ、手計算では大変で、方針が分かった後にアルゴリズムの力は必要だが。

分母が $N$ 以下の Farey数列（の $1$ より大きいところも作ったもの）を考える。
$\sqrt{A}$ がどこに入るか考えて、そのすぐ左（一致も含む）にある有理数を $r$ とする。
すると、Farey数列の性質から、$\sqrt{A}\times i$ と $r\times i$ の整数部分は $1\leq i\leq N$ 全てで一致する。

よって、$\sum_{i=1}^N\lfloor \sqrt{A}\times i \rfloor=\sum_{i=1}^N\lfloor r\times i \rfloor$ としてよい。
あとは、$r$ を整数部分と小数部分に分けて、整数部分はfloor の外に出せばよい。
整数部分は単純な等差数列の総和、小数部分はただの `floor_sum`。
整数部分とわけずにACL の `floor_sum`に投げるとオーバーフローするので注意。

最近接分数のアルゴリズムに何を使うかにもよるが、解答例では Stern-Brocot木を使う。
計算量は $1$ ケースあたり $O(\log N+\log A)$ である。

## 具体例での動作

入力を受け取る。

```text
q: 1
n: 5
a: 6
```

分母が $5$ 以下の分数のうち、$\sqrt{6}$ 以下で最大のものを求める。
まず、$2^2<6<3^2$ なので、$\frac21$ と $\frac31$ の間にあることがわかる。

Stern-Brocot木の考え方で、上下の境界の分子同士、分母同士を足した分数を調べる。
この分数と $\sqrt{6}$ との大小は、両辺の $2$ 乗を比較すればわかる。
同じ側の境界の更新が続くときは、まとめて進めることができる。

<!-- table-row-header: false -->
| 下側の境界 | 上側の境界 | 絞り込み |
| :---: | :---: | :--- |
| $\frac21$ | $\frac31$ | 初めの範囲 |
| $\frac21$ | $\frac52$ | $5^2>6\times 2^2$ |
| $\frac{12}{5}$ | $\frac52$ | 下側を $\frac73,\frac{12}{5}$ と進める |

最後の範囲では $12^2<6\times 5^2$ である。
次に調べる分数は $\frac{17}{7}$ だが、分母が $5$ を超えている。
よって、下側の最近接分数は $r=\frac{12}{5}$ となる。

整数部分と小数部分に分けると、$r=2+\frac25$ である。
整数部分から得られる和は $2\times\frac{5\times6}{2}=30$ である。

小数部分から得られる和は、以下の通り。
$$
\sum_{i=1}^{5}\left\lfloor\frac{2i}{5}\right\rfloor
=\sum_{i=0}^{4}\left\lfloor\frac{2i+2}{5}\right\rfloor
$$

これはAtCoder Libraryを用いて `floor_sum(5,5,2,2)` で求められる。
各項は順に $0,0,1,1,2$ であり、和は $4$ となる。

整数部分と小数部分から得られた和を合わせ、答えは $30+4=34$ となる。

## 注意点

最近接分数の分子や $N(N+1)/2$ は `int` 型からはみ出るので、`long long` 型を用いること。
平方根との大小比較に使う分子の $2$ 乗は `long long` 型からもはみ出るので、`__int128` 型を用いること。
整数部分の総和を計算するときは、$N(N+1)/2$ の段階で mod を取ってから整数部分を掛けること。
