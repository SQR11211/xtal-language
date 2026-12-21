# Fiber、例外與可重入的控制流

[English](../08-fiber-exception.md) · [日本語](../ja/08-fiber-exception.md) · **繁體中文**

### 把 yield 看成兩個方向
```xtal
f: fiber(x){
    y: yield x+1;
    yield y*2;
}
println(f(4));       // 5：進入 fiber，交出第一個值
println(f(7));       // 14：上次 yield 表達式得到 7，繼續到下個 yield
println(f.is_alive); // true：就在最後一個暫停點，尚未退出
f();                 // 走完函式
println(f.is_alive); // false
```
probe 09；`yield 5` 不是等五秒或五幀。呼叫端不再次恢復，Fiber 就不會自己前進。第一次呼叫的形參和第二次傳回 yield 表達式的值是不同通道；上游測試還含多值 (20,40) 傳回 Fiber。說明文中的排程器只是示範宿主策略，不能倒推語言週期；舊說明示意使用的 is_finished 和 r483 實際的 is_alive 也不要混用。[test/test_fiber.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_fiber.xtal) [src/xtal/xtal_bind.cpp:439–455](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L439-L455)

|狀態或事件|應觀察什麼|
|---|---|
|建立、尚未進入|作者測項中 is_alive 為真，主體中的輸出仍未發生。|
|暫停於 yield|維持執行位置、局部與返回者之間的值；下一次呼叫恢復。|
|最後 yield 之後但尚未恢復|仍 alive，不能僅因「預期最後一幀已送出」就清理。|
|正常返回／中途離開|不要再把它當持續資料源。本版暴露 halt、reset、block_break 等不同入口；它們不是同一事件。|
|錯誤|在第一個 yield 前後可能由不同次呼叫收到錯誤；上游 except0／except 分開測。|

### Fiber 不是 Thread
Fiber 與 Fun、Iterator 關聯，可接 each 或區塊。它不需要 OS 執行緒。相反，Thread、Mutex 的註冊包在 `#ifndef XTAL_NO_THREAD`；r483 預設設定檔明確 **定義了該巨集**。即使 GCC Makefile 傳 pthread TLS 旗標、連結 pthread，預設 CLI 仍查不到 Thread。probe 28 和作者兩個 thread 失敗案例正好證實此界線。其他組態可以重新研究，但本書沒有聲稱實測多執行緒。[src/xtal/xtal_setting.h:18–35](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_setting.h#L18-L35) [src/xtal/xtal_bind.cpp:558–588](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L558-L588)

### throw、catch、finally
probe 10 在內 try 主體 throw 字串，先執行內 finally 追加 F，再由外 catch 追加 C，輸出 FC。作者說明將正常離開、break、continue、return、throw 都列為 finally 應清理的路徑；上游 `test_except.xtal` 檢查其中多種組合。例外類別有 message、backtrace 等入口；CompileError（編譯失敗）與 RuntimeError（開始執行後的錯誤）要分開。catch 語句與表達式形式也不同，例如作者測例可用 `… catch(e) …` 回傳替代值。[doc/doc.cpp:1948–1995](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/doc/doc.cpp#L1948-L1995) [test/test_except.xtal](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/test/test_except.xtal) [src/xtal/xtal_bind.cpp:802–906](https://github.com/SQR11211/xtal-language/blob/e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3/src/xtal/xtal_bind.cpp#L802-L906)

**除錯原則**：看見缺名字先檢查是否本就由宿主／編譯選項提供，再查 frame；不要因為 message 沒載入就把 XRE1021 寫成「逾時」。一般 CLI 可把未處理例外印在 stderr 而 exit 0，測試時 stdout、stderr、退出狀態三者缺一不可。


[回到首頁](README.md)
