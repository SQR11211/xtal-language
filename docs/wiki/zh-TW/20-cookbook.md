# 進階讀法：九個可直接採用的判讀配方

[English](../20-cookbook.md) · [日本語](../ja/20-cookbook.md) · **繁體中文**

本頁適用於已能跑程式，卻經常在看似相近的寫法間判錯的人。下列「原碼」指該提交的具體實作，不能外推成所有客製 Xtal 都一樣。

**① 判斷操作是否修改原集合。** Array::slice(start,n) 建新陣列，Array::splice(start,n) 則取 slice 後 erase 同一段；clone 以同一批元素參考建新陣列，沒有遞迴複製每個元素。op_cat 先 clone 後 cat_assign，而不是一律就地。要測共用，先比較兩個外層 identity，再放一個可變元素檢查內層。遇到檢查索引範圍的函式時，還要確認 VM 是否已設例外；不能因 C++ 分支寫 return undefined 就說腳本「只會取得 undefined」。[src/xtal/xtal_array.cpp:272–359](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_array.cpp#L272-L359) [test/test_array.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_array.xtal)

**② Map 判缺值，而不是看布林。** Map::op_at 從 table 取找得到的值，否則回傳 default_value_，初始為 undefined。`m.default_value=7` 用的是公開 setter，並不是為所有缺鍵實際插入新值。`pairs`、`keys`、`values` 分別以不同模式建立 iterator；若要保留鍵，別先選 values 再猜順序。[src/xtal/xtal_map.cpp:5–77](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_map.cpp#L5-L77) [src/xtal/xtal_bind.cpp:394–423](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L394-L423)

**③ 掌握 Iterator 哪些做完、哪些延後。** collect/map 和 select/filter 分別互為別名；take(n≤0) 的實作直接返回 null，並不建一個明確型別叫 EmptyIterator 的物件。take(n>0) 建 Fiber 消費來源並在達數量時 break；find 在第一個符合時立即回傳；inject 以 init 做左折疊；with_prev 第一項的 prev 是 undefined。要呈現「前兩個處理完才可讀第 3 個」的流程，務必放有副作用觀察點，而非只看最後陣列。[src/xtal/xtal_bind.cpp:1758–1818](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1758-L1818) [src/xtal/xtal_bind.cpp:1886–1911](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L1886-L1911)

**④ 先還原運算子層級，再搬語法。** 解析器分了 loop/catch、三元、||、&&、|、^、&、比較（含 is 與 in）、位移、加減與串接、乘除餘數、前綴、索引/send/call/range、member/namespace 與 once 等類別。這是 enum 的關係，不是把任何有空白的式子生硬按 enum 排序；parser 還會檢查語句環境與優先級／間距。先為混雜表達式明確加括號再做對照；負案例 16 就是為防誤判。[src/xtal/xtal_parser.cpp:751–814](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L751-L814) [src/xtal/xtal_parser.cpp:1010–1044](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_parser.cpp#L1010-L1044)

**⑤ XPEG 的 pattern 不等於已找到的 match。** `decl()` 先創造可填內容的節點，稍後設 `.body` 可描述遞迴文法；要匹配整串加上 bos/eos。scan 得到匹配序列、cap 保留命名結果、node/leaf 可構樹；對每個想接受的字串至少配一個看似相同的拒絕例，尤其要測多餘尾端。已提供的「abc」與「abcd」就是一對。[test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) [src/xtal/xtal_bind.cpp:2208–2357](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L2208-L2357)

**⑥ 原碼實際註冊的名字優先於字典拼法。** 例如框架使用 `name#Test`，不是以函式名 test 前綴發現測項；XPEG 舊例可見 `degit` 拼字。把識別字「修成正常英文」可能改語義。讀說明遇到字母大小寫、錯字或過期示例，先看 parser/binder 和有輸出的探針，再決定是否保留。[test/test_xpeg.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_xpeg.xtal) [test/exec.xtal:42–63](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/exec.xtal#L42-L63)

**⑦ 觀察資料、方法與類別不是同層。** `x.y` 可能調 getter，`x::y` 可能只拿成員，`x.y = 0` 可能調 setter，`x.?y()` 缺成員返回 undefined。要判斷是否開放 API，先看對外名稱登記和可見性，再看呼叫；單列 private C++ 方法不算。當讀者要驗證「改一層就生效」，用 probe 07 與第 11 章 C++ example 可區分 VM 內 getter 與 host binder。[doc/doc.cpp:937–982](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L937-L982) [src/xtal/xtal_bind.cpp:186–208](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L186-L208)

**⑧ 讀實作時留意 build 選項、非執行區與測試 discover。** `#ifndef XTAL_NO_THREAD` 下看得到函式不等於目前 binary 暴露它；`//Xdef_method…` 是註解；示例內 `//assert` 不驗證任何事；test_empty 和其他只有註解或空白的檔不能當作有測項。反射直接列舉也不含所有繼承與懶註冊。這是附錄刻意將「來源表」「直接列舉」「有通過的行為」分開的原因。

**⑨ 準備一個可反駁的小預測再讀結果。** 例如：「四值進兩格會捨棄末兩個」、「Fiber 最後一次 yield 就死了」、「Thread 因有 pthread 旗標所以存在」。這三句各自只需一個小例就能推翻。將被推翻的舊假設記作負例，再保留具體版本、stdout/stderr 和來源連結；比讓下一個讀者重看幾十份不透明對話更有用。


[回到首頁](README.md)
