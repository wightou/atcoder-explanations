---
contest: ABC486
problem: A
problem_title: "Phonetic Alphabet"
problem_title_ja: "通話表"
problem_url: https://atcoder.jp/contests/abc486/tasks/abc486_a
submission_url: https://atcoder.jp/contests/abc486/submissions/81172836
tags:
  - 入出力
  - int型
  - string型
  - char型
  - forループ
  - if分岐
  - vector
tag_note:
---

## 考え方

入力は整数と文字列なので、`int` 型と `string` 型の変数を用意し、`cin` で入力を受け取る。

forループとif文で以下のような形を作り、1文字ずつ対応単語に変換していけばよい。

```cpp
for (int i=0; i<n; i++) {

  if (s.at(i)=='A') {
    // Aだったときの処理
  }

  else if (s.at(i)=='B') {
    // Bだったときの処理
  }

  else if (s.at(i)=='C') {
    // Cだったときの処理
  }

}
```

if文の中で直接 `cout` してもいいし、出力用の配列に記録していきまとめて出力してもよい。
出力時、対応単語を出力した後に半角スペースの出力を忘れずに。

この場合、最後の単語の後によけいな半角スペースはない方が美しい。
ただし、AtCoderでは行末の余計な半角スペースは不問とされる。
難しければ最後の単語の後ろにも半角スペースを出してしまってよい。

## 入力例1での動作

入力を受け取る。

```text
n: 3
s: "ABC"
```

文字列を前から順に見ていくと、`'A'` は `"Alpha"`、`'B'` は `"Bravo"`、`'C'` は `"Charlie"` に変換される。
これらを半角スペース区切りで出力すると、`Alpha Bravo Charlie` となる。
