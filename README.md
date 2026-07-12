# これは何か
これは私の修士論文です。AIのテスト用に公開します。

## デコーダーのビルドと実行

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic decoder.cpp -o decoder
./decoder
```

サンプルでは、誤り位置 `[1 : a : 1]` が出力されます。

## 回帰テスト

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic decoder_test.cpp -o decoder_test
./decoder_test
```
