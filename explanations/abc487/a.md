---
contest: ABC487
problem: A
problem_title: "Inch"
problem_title_ja: "インチ"
problem_url: https://atcoder.jp/contests/abc487/tasks/abc487_a
submission_url: https://atcoder.jp/contests/abc487/submissions/81339584
tags:
  - 入出力
  - int型
  - char型
  - if分岐
  - 四則演算
tag_note:
---

## 考え方

入力は整数が $2$ つなので、`int` 型の変数 $2$ つ用意し、`cin` で入力を受け取る。

さて、$2$ 人の身長の単位を揃えて比較すればよい。
つまり、$A\times 2.54$ と $B$ の大小を比較すればよい。

ただし、小数は若干誤差が出る場合があるので、できれば使用を避けたい。
そこで、両辺を $100$ 倍して、$A\times 254$ と $B\times 100$ の比較などにするとよい。
（とはいえ、この $A$ 問題では一致する入力が来ないため、小数さえ使っていればおそらく影響はない）

判定の結果にあわせて `'A'` または `'B'` を出力すればよい。
if文の中で直接 `cout` してもいいし、出力用の変数を用意して書き換えてもよい。

## 入力例1での動作

入力を受け取る。

```text
a: 40
b: 123
```

$254\times A=254\times 40=10160$ であり、$100\times B=100\times 123=12300$ である。
$254\times A<100\times B$ なので、ブラジリアン高橋君のほうが高身長である。
したがって、`B` を出力する。
