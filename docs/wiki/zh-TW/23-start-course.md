# 從零學 Xtal：動手執行第一支程式

[English](../23-start-course.md) · [日本語](../ja/23-start-course.md) · **繁體中文**

不必先會另一種程式語言。這套課程會一步步做出小型活動時間統計工具。文中列出的輸出都用原作者的 Xtal 1.1.0.0（SVN r483）跑過，每題練習都有可執行的解答。第一次寫程式的人建議照順序讀；參考章是遇到問題時查閱用的，不必先讀完。

## 選擇要在哪裡執行

**Linux：** 直接在 Linux 終端機繼續。以下步驟已用 Linux x86-64 的 Debian 13 和 GCC 實測。

**Windows：** 使用 Windows 11 或符合條件的 Windows 10 時，可參考[微軟官方 WSL 安裝指南](https://learn.microsoft.com/en-us/windows/wsl/install)。WSL 是 Windows 的 Linux 子系統，可以在 Windows 裡開一套 Linux 環境。安裝完成並視需要重新啟動後，從開始選單開啟你安裝的 Linux 發行版（例如 Ubuntu）。第一次開啟時若要求建立 Linux 使用者，先完成設定。本課程的 Linux 指令要在該終端機執行，不要貼到 PowerShell 或命令提示字元。

**macOS：** 可使用另外一台 Linux 電腦，或在 Linux 虛擬機器（VM）裡執行這些指令。本書記錄的是 Linux x86-64 實測結果；原生 Windows、WSL、原生 macOS，以及在 macOS 上開的 Linux 虛擬機器，都沒有實測。

## 開始前：編輯器、終端機、工作目錄

**文字編輯器**把你輸入的內容存成檔案。這裡要存純文字，不是文書處理軟體的文件。**終端機**負責執行你輸入或貼上的指令。腳本可以命名為 `hello.xtal`，注意編輯器有沒有另外加上 `.txt`，那會變成另一個檔名。**工作目錄**是相對檔名的起點。在 Linux，`pwd` 印出你現在在哪個資料夾，`ls` 列出看得到的檔案，`cd xtal-r483` 則換到那個資料夾。這些是終端機指令，不要寫進 Xtal 腳本。

## 從新資料夾取得 Linux 直譯器

開啟終端機。這條指令逐一檢查工具，找到就印出位置，缺少則印 `missing:` 和工具名稱。Git 下載版本庫的檔案，make 按建置步驟執行，g++ 編譯 C++，ar、ranlib 和 strip 處理函式庫與執行檔。建置也會連結系統的 POSIX 執行緒函式庫。Python 3 只有要跑自動驗證時才需要。

```sh
for tool in git make g++ ar ranlib strip; do command -v "$tool" || printf 'missing: %s\n' "$tool"; done
```

如果你用的是 **Debian 13** 或 **Ubuntu 24.04**，而且缺少工具，可用下面兩行安裝所需套件。這些指令要有 `sudo` 管理權限；工具已齊全就跳過。其他 Linux 發行版請使用各自的套件名稱。Debian 的 [build-essential](https://packages.debian.org/trixie/build-essential) 提供編譯與建置所需套件，[binutils](https://packages.debian.org/trixie/binutils) 提供處理二進位檔的工具。也想跑選用驗證時，再用同一個套件管理工具安裝 `python3`。這是套件安裝提示，不是宣稱我們在另一套環境重新安裝並驗證。

```sh
sudo apt update
sudo apt install git build-essential binutils
```

選一個新的工作資料夾，以下用主資料夾（`$HOME`）裡的 `xtal-learning`。若你已在同名資料夾下有一份 `xtal-r483`，請改工作資料夾的名字，不要覆蓋。只複製指令的文字，不包含終端機提示符號、Markdown 圍欄或顯示的結果。中途若有指令失敗，先處理它再往下。最後一行的 `-v` 是詢問剛建好的程式版本。

```sh
mkdir -p "$HOME/xtal-learning"
cd "$HOME/xtal-learning"
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
make -C gcc -j4 xtal
bin/xtal.exe -v
```

版本確認成功會印出 `xtal 1.1.0.0`。停留在 `xtal-r483`，就在這裡用 UTF-8 純文字建立自己的腳本。舊原始碼的 checkout 沒有這些新教材，第一支程式從這個網頁複製就好，不必先跑作者測試。之後若想把教材範例和驗證工具放在本機，請在另一個資料夾另行複製已公開的 Wiki，文件那份不要切換到舊原始碼版本。

```sh
git clone https://github.com/SQR11211/xtal-language.git ../xtal-course-docs
W="$(cd ../xtal-course-docs/docs/wiki && pwd)"
python3 "$W/verify_curriculum.py" "$PWD/bin/xtal.exe"
```

這段選用步驟是從 `xtal-r483` 開始執行，把 Wiki 放到原始碼旁邊，`W` 記住 Wiki 的位置。只想用瀏覽器上課就略過。包含作者測試程式的完整重現步驟見[第 14 章](14-verification.md)。以上在 Linux 驗證，這個建置雖然用 `.exe` 副檔名，卻不需 Wine。

## 第 1 課：讓終端機印出兩行

把 Xtal 程式碼區塊貼到專案最上層的 `hello.xtal`，存檔後在終端機執行 `bin/xtal.exe hello.xtal`。不要把 Markdown 圍欄或預期輸出一起貼進腳本。引號包起來的是**字串**，也就是存放文字的值。`println(...)` 是內建函式的呼叫，括號裡放要交給它的東西。它會印出該值並換行。第二次呼叫時，Xtal 先算 `2 + 3`，再把結果交給函式。此處的分號標出每條陳述式的結尾。

[可執行腳本](../course/01-hello.xtal)

```xtal
println("Hello, Xtal!");
println(2 + 3);
```

預期輸出：

```text
Hello, Xtal!
5
```

### 故意讓它失敗一次

把下方程式另存成一支檔案，再用相同方式執行。這個拼字錯誤是故意的。標準輸出應為空，錯誤訊息會出現 `XRE1021` 和 `prnitln`。即使如此，這個 r483 命令列工具仍可能回傳結束碼 0。對照能執行的腳本，把名字改回 `println` 就能修好。若訊息是找不到檔案，先檢查 `pwd`、`ls`，再考慮改腳本。若一直看到舊輸出，確認你有儲存，而且跑的是剛存好的那支檔案。 診斷會寫到**標準錯誤**（stderr），正常印出的文字則去**標準輸出**（stdout）。終端機可以把兩者顯示在同一個畫面。改好後重跑，標準輸出應該只有 `This name is misspelled` 這一行，不再出現診斷。

[可執行腳本](../course/01-bad-name.xtal)

```xtal
prnitln("This name is misspelled");
```

### 練習與解答

新建腳本，先印出 `My first Xtal program`，再印出七乘四的結果。請用兩次呼叫，乘法不要放進引號。先預測會看到哪兩行，動手完成後再對照解答。

[可執行腳本](../course/01-exercise.xtal)

```xtal
println("My first Xtal program");
println(7 * 4);
```

預期輸出：

```text
My first Xtal program
28
```

## 下一步

- [第 2–3 課：替值命名、做判斷和重複執行](24-course-values-and-loops.md)。

- [第 4–5 課：函式、回傳值和物件](25-course-functions-and-objects.md)。

- [第 6–7 課：暫停、處理錯誤並完成統計工具](26-course-fibers-and-project.md)。

這條路線的目標，是讓你能自己寫與除錯小腳本。全部做完後，可以用技術實驗與參考章查精確的邊界行為及 C++ 整合。想一次跑完共用範例，可使用[教材驗證工具](../verify_curriculum.py)。

[Wiki 目錄](README.md)
