# 進階讀法：九個可直接採用的判讀配方

[English](../20-cookbook.md) · [日本語](../ja/20-cookbook.md) · **繁體中文**

能跑腳本之後，可以試著比較這些看起來很像、行為卻不同的寫法。每個小練習都從可以驗證的預測開始。這裡說的**原始碼佐證**，只指固定的 r483 實作，不包含自訂宿主或其他版次。

**1. 原本的陣列會不會被改掉？** `Array::slice(start,n)` 取一段做成新陣列，`splice` 則傳回這段並從原陣列移除。可以在兩種呼叫之後都看看原陣列還剩什麼。`clone` 複製的是元素參照，不是所有參照指向的物件；放一個可修改的元素進去再複製，觀察改一邊後另一邊看到了什麼。`op_cat` 是先複製陣列再呼叫 `op_cat_assign`，而不是永遠直接接在原本的陣列後。C++ 方法遇到越界可能設定錯誤後傳回 `undefined`，但這並不代表腳本成功讀到了 `undefined`。 [src/xtal/xtal_array.cpp:272–359](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L272-L359) · [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal)

**2. 找不到鍵時，結果會不會像是真的有存值？** `Map::op_at` 找得到鍵就傳回內容，否則傳回缺鍵預設值。預設原本是 `undefined`。`m.default_value=7` 只改預設，不會插入新鍵。`pairs`、`keys` 和 `values` 提供不同的迭代方式。若還會用到鍵，就連同值一起保留，不要到最後才從迭代順序猜鍵是什麼。 [src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) · [src/xtal/xtal_bind.cpp:394–423](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L423)

**3. 每個值到底在什麼時候處理？** `collect` 和 `map` 是同一個方法的不同名稱，`select` 和 `filter` 也是。`take` 的數量小於或等於零時，傳回 `null`；大於零時給一個取到指定數量就停下的 Fiber。`find` 找到符合的項目就停止，`inject` 從 `init` 開始累積結果，而 `with_prev` 第一次給的「上一個值」是 `undefined`。如果取值時機很重要，在處理當下印記號；只看最終陣列，無法判斷第三個項目是什麼時候被要求的。 [src/xtal/xtal_bind.cpp:1758–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1818) · [src/xtal/xtal_bind.cpp:1886–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1911)

**4. 先弄清楚怎麼分組，再改寫語法。** 剖析器會區分迴圈或 catch、條件式、邏輯 OR／AND、位元 OR／XOR／AND、含 `is` 和 `in` 的比較、位移、加減與串接、乘除及餘數、前綴運算、索引／送出呼叫／函式呼叫／範圍、成員或命名空間存取，以及 `once`。有了這些層級，仍不能忽略另外的空白規則。用括號框住你想先算的部分，比較結果；探針 16 就是編譯器拒絕的排法。 [src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) · [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044)

**5. 這個模式有比對到整份輸入嗎？** 要寫遞迴規則時，可以用 `decl()` 先保留一個文法節點的位置，之後再設定 `.body`。`bos` 和 `eos` 會固定兩端，因此第 10 章的例子接受 `abc`，不接受 `abcd`。`scan` 逐一取比對結果，`cap` 保存具名擷取，`node` 和 `leaf` 用來組成樹。測試時，可為每個會通過的字串配一個非常相近、卻應被拒絕的例子，例如尾端多一個字元。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [src/xtal/xtal_bind.cpp:2208–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2208-L2357)

**6. 拼法是不是介面的一部分？** 作者的測試程式找的是 `name#Test`，不是測試名稱的某個前綴。XPEG 也保留歷史拼法 `degit`。改字母或大小寫，就可能讓程式查到不同名稱。看到疑似錯字，先看剖析器和綁定實際接受的拼法，再用同樣的寫法動手跑。 [test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) · [test/exec.xtal:42–63](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L42-L63)

**7. 這是在讀屬性、呼叫方法，還是取出成員本身？** `x.y` 可能呼叫讀取方法，`x::y` 則可只取出成員不執行，`x.y=0` 可能呼叫 `set_y`；若成員不存在，`x.?y()` 傳回 `undefined`。要判讀結果，先看公開的名稱與存取權限。C++ 有一個成員，不代表腳本也能看到。可以對照探針 07 與第 11 章的 C++ 宿主，把腳本自身的存取與跨到原生程式碼的存取分開測。 [doc/doc.cpp:937–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L937-L982) · [src/xtal/xtal_bind.cpp:186–208](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L208)

**8. 這段程式真的進了目前的建置嗎？** 建置設定可能排除 `#ifndef XTAL_NO_THREAD` 裡的整段程式。註解中的 `Xdef_method` 與 `//assert` 也不會註冊或測到任何東西。空檔案不是測試案例，直接列出成員也可能漏掉繼承或延後註冊的名稱。因此本書把原始碼宣告、直接列舉的結果和實測行為分開記錄。

**9. 先把預測寫下來。** 例如「四個值用兩格接，最後兩個會不見」、「Fiber 在最後一次 yield 就結束」或「連結 pthread 就能看到 Thread」。這些都是可以用短測試推翻的具體說法。把不成立的預測、固定原始碼與實際標準輸出、錯誤一起記下來，下一位讀者就能重跑，不必翻很久的對話找脈絡。


[回到首頁](README.md)
