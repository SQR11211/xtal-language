# Learn Xtal from zero: run your first program

**English** · [日本語](ja/23-start-course.md) · [繁體中文](zh-TW/23-start-course.md)

You do not need to know another programming language. These lessons build a small activity tracker one piece at a time. Every listed output comes from the original author's Xtal 1.1.0.0 (SVN r483); the exercises have runnable answers. Go in order if you are new. The reference chapters are for looking up details, not prerequisites.

## Choose where to run the course

**Linux:** Continue in your Linux terminal. These steps were tested on Debian 13 on Linux x86-64 with GCC.

**Windows:** On Windows 11 or a compatible Windows 10 build, follow [Microsoft’s WSL installation guide](https://learn.microsoft.com/en-us/windows/wsl/install). WSL (Windows Subsystem for Linux) lets you run a Linux environment inside Windows. After setup and any restart, open your Linux distribution (for example, Ubuntu) from the Start menu and finish creating its Linux user if prompted. Run the course’s Linux commands in that terminal, not in PowerShell or Command Prompt.

**macOS:** Use a Linux machine or a Linux virtual machine (VM) and run the commands inside Linux. The documented test run was on Linux x86-64; native Windows, WSL, native macOS and macOS-hosted VMs were not tested for this guide.

## Before you type: editor, terminal, working directory

A **text editor** saves the words you write. Use plain text, not a word processor document. The **terminal** runs commands you type or paste into it. Save a script with a filename such as `hello.xtal`; if your editor silently adds `.txt`, the filename is different. Your **working directory** is the folder that relative filenames start from. On Linux, `pwd` prints the current folder and `ls` lists the visible files. A command such as `cd xtal-r483` changes that folder; do not put shell commands inside the script.

## Get the Linux interpreter from a fresh folder

Open a terminal. This command checks each tool and prints its location if found, or `missing:` followed by its name if not. Git downloads the checked-in files; make follows the build recipe; g++ compiles C++; ar, ranlib and strip handle the built library and executable. The build also links the system's POSIX thread library. Python 3 is not needed until you choose to run the automated checks.

```sh
for tool in git make g++ ar ranlib strip; do command -v "$tool" || printf 'missing: %s\n' "$tool"; done
```

On **Debian 13** or **Ubuntu 24.04**, use the commands below if a tool is missing. The commands require administrator permission (`sudo`); skip them if your tools are already present. Other Linux distributions use their own package names. Debian's [build-essential](https://packages.debian.org/trixie/build-essential) supplies the compiler and build dependencies, while [binutils](https://packages.debian.org/trixie/binutils) provides the binary tools. If you also want the optional checker, install `python3` with the same package manager. This is package guidance, not a different environment we installed and tested.

```sh
sudo apt update
sudo apt install git build-essential binutils
```

Choose a new folder for your work. These commands use `xtal-learning` in your home folder (`$HOME`). If you already have a folder by that name containing an `xtal-r483` checkout, pick another folder name rather than overwriting it. Copy the lines only: no shell prompt, Markdown fences, or displayed output. A command that reports a failure needs to be fixed before you move to the next one. In the last line, `-v` asks the built tool for its version.

```sh
mkdir -p "$HOME/xtal-learning"
cd "$HOME/xtal-learning"
git clone https://github.com/SQR11211/xtal-language.git xtal-r483
cd xtal-r483
git checkout --detach e26c24b4b2f10ff0a2b82a7c7774a7ee45d042a3
make -C gcc -j4 xtal
bin/xtal.exe -v
```

A successful version check ends with `xtal 1.1.0.0`. Stay in `xtal-r483` and create your own UTF-8 plain-text script there. The historical source checkout does not contain these new lesson files; for the first program, just copy the block from this webpage. You do not have to run the author’s tests. For local lesson files and the optional checker later, keep a separate clone of the published Wiki, without checking that copy out to the old source revision.

```sh
git clone https://github.com/SQR11211/xtal-language.git ../xtal-course-docs
W="$(cd ../xtal-course-docs/docs/wiki && pwd)"
python3 "$W/verify_curriculum.py" "$PWD/bin/xtal.exe"
```

That optional block starts in `xtal-r483`; it keeps the Wiki next to the source. `W` remembers the Wiki's location. If you only want to follow the course in the browser, skip it. For the fuller reproduction including the original test runner, see [chapter 14](14-verification.md). These instructions are verified on Linux; the `.exe` suffix on this build does not require Wine.

## Lesson 1: make two lines appear

Copy the Xtal block into `hello.xtal` at the checkout root and save it. In the terminal, run `bin/xtal.exe hello.xtal`. Do not type the Markdown fences or the expected output into the script. The quoted text is a **string**, a value that stores text. `println(...)` is a built-in function. The parentheses hold what you hand to it; `println` prints that value and ends the line. Xtal evaluates `2 + 3` before passing the result to the second call. The semicolon marks the end of each statement here.

[Source script](course/01-hello.xtal)

```xtal
println("Hello, Xtal!");
println(2 + 3);
```

Expected output:

```text
Hello, Xtal!
5
```

### Read a failure on purpose

Save the following as a separate file and run it the same way. The misspelling is intentional. There should be no ordinary output; look for `XRE1021` and `prnitln` in the diagnostic. This r483 CLI can still exit with code 0. To fix it, compare the called name to the working file and spell it `println`. If you get a message about a missing file instead, check `pwd` and `ls` before editing Xtal. If the old result persists, check that you saved the same file you executed. That diagnostic is **standard error** (stderr), while the ordinary printed text is **standard output** (stdout). A terminal can display both together. Rerun your corrected file; now it should print exactly `This name is misspelled` to stdout and no diagnostic.

[Source script](course/01-bad-name.xtal)

```xtal
prnitln("This name is misspelled");
```

### Exercise and answer

Make a fresh script that prints `My first Xtal program` and then the result of multiplying seven by four. Use two calls and do not put the multiplication in quotation marks. Predict both lines before running. Compare with the answer after your attempt.

[Source script](course/01-exercise.xtal)

```xtal
println("My first Xtal program");
println(7 * 4);
```

Expected output:

```text
My first Xtal program
28
```

## Where to go next

- [Lessons 2–3: name values, make decisions, and repeat work](24-course-values-and-loops.md).

- [Lessons 4–5: functions, return values and objects](25-course-functions-and-objects.md).

- [Lessons 6–7: pausing, handling errors and building the tracker](26-course-fibers-and-project.md).

This path is for learning to write and debug small scripts yourself. Once you finish it, the technical labs and reference explain exact edge cases and C++ integration. For a complete run of the shared fixtures, see the [curriculum checker](verify_curriculum.py).

[Wiki contents](README.md)
