---
contest: ABC488
problem: B
problem_title: "Abstract"
problem_title_ja: "抄録"
problem_url: https://atcoder.jp/contests/abc488/tasks/abc488_b
submission_url: https://atcoder.jp/contests/abc488/submissions/81479073
alternative_submission_urls:
  - label: 別解
    url: https://atcoder.jp/contests/abc488/submissions/81479088
tags:
  - set
  - イテレータ
tag_note: A問題以下レベルの内容は省略。
---

## 考え方

文字の重複を省くといえば `set` の出番。
`set<char>` を用意して、$S$ にある文字を $1$ つずつ入れていく。
終わったら、これの中身を $1$ 文字ずつ、範囲for文か何かを使って出力すればよい。

正解が複数あるため、入力例を動かしたときに模範解答と一致するとは限らない。
合っているかは自分の目で丁寧に確認すること。

## 入力例1での動作

入力を受け取る。

```text
s: "programming"
```

文字列の文字を順に `set` に入れていくと、重複する `'r'`、`'m'`、`'g'` は $1$ 個ずつにまとまる。
全ての文字を処理した後の `set` の中身は次の通り。

```text
{'a', 'g', 'i', 'm', 'n', 'o', 'p', 'r'}
```

`set` の中身を昇順に連結すると、答えは `agimnopr` となる。

## 別解

実は、文字列を `set` コンストラクタに渡し、その `set` を文字列コンストラクタに渡すだけで完了する。
イテレータを使いこなす必要はあるが。
