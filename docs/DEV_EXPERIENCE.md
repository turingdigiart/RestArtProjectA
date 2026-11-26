# DEV EXPERIENCE｜RestArtProjectA（EasyC++ 教学工程）

> 规则依据：中控 `DEC-ORG-075`。每条经验四段缺一不可：**现象 / 根因 / 修法 / 边界**。
> 只追加、不重排、不删号；过时条目标注「已失效（原因）」而不是删掉。
> 编号 `EX-NNN` 按发现顺序递增，**不回收号**。

## 编号断档说明（务必先读）

本文件原为 `EX-001～013`（2026-10-31 首次落地），但该版本**从未提交进 Git**，也只存在于旧开发机的工作副本里；
旧机退役后原文件已丢失，且 `J:\BaiduSyncdisk` 全盘搜索不到任何副本。

按「不回收号」原则，`EX-001～013` 的编号**永久保留为空洞**，不重写、不复用。
本文件自 **EX-014** 重新起记，内容只包含重新建库后**实际复现并验证过**的经验。

---

## EX-014｜Project02 编译失败：同一作用域重复定义

**现象**

`premake5 vs2022` 生成工程后，11 个示例工程里 **10 个编译通过，只有 Project02 失败**：

```
Project02\src\main.cpp(27,7): error C2374: 'b': redefinition; multiple initialization
Project02\src\main.cpp(28,7): error C2371: 'c': redefinition; different basic types
Project02\src\main.cpp(29,7): error C2371: 'd': redefinition; different basic types
Project02\src\main.cpp(33,7): error C2371: 'f': redefinition; different basic types
```

**根因**

不是环境问题，是源码本身不成立。`main.cpp` 在第 21 行已经 `bool b = true;`，第 15/17/18 行已有 `char c`、`float f`、`double d`；
而第 25–36 行那段「均为真 / 均为假」的演示块**又在同一个作用域里**声明了 `a/b/c/d/e/f/g/h`，
其中 `b/c/d/f` 与前面重名且类型不同。C++ 不允许同作用域重复声明，与编译器无关。

更隐蔽的一点：这段演示块写在 `return 0;` **之后**，本身就是不可达代码——即使名字不冲突也不会执行。

**修法**

作者意图是演示 bool 的真假转换，不是要它参与主流程。把它包进独立作用域并移到 `return` 之前：

```cpp
    // 均为真
    {
        bool a = true;
        bool b = 1;
        bool c = 2;
        bool d = -1;
        (void)a; (void)b; (void)c; (void)d;
    }

    // 均为假
    {
        bool e = false;
        bool f = 0;
        bool g = NULL;
        void* ptr = nullptr;
        bool h = ptr;
        (void)e; (void)f; (void)g; (void)h;
    }

    return 0;
```

**边界**

- 这条只说明「当前这份源码编译不过」，不代表 Project02 的教学设计有错；**改法取决于作者想演示"非法重定义"还是"bool 转换"**，动代码前必须先确认意图。
- 如果原意就是演示「这样写会报错」，那正确做法是把这段放进注释或单独的 `#if 0` 块，而不是让它参与编译。
- 不要用 `/permissive-` 之外的「放宽标准」去糊过去——那会让其余 10 个工程的严格性一起下降。

**修订（2026-10-31）**：图灵老师确认为「演示 bool 转换」意图，已按上面的第一方案修复——
演示块包进独立 `{}` 作用域并移到 `return 0;` 之前，块内**保留原变量名**（遮蔽合法，教学注释不用改）；
同时把文件从 GBK 转成 UTF-8 无 BOM（连带消掉 C4828）；并补上 `std::cout` 输出——
`<iostream>` 原本被包含却从未使用，正是原意要打印的证据。

修复后 **11/11 工程全部构建通过**，`Project02.exe` 实际输出：

```
均为真: 1 1 1 1
均为假: 0 0 0 0
```

残留 2 条 C4305（`int` → `bool` 截断）**故意不压**，因为那正是本示例要讲的隐式转换。

---

## EX-015｜Project02 源码是 GBK，工程按 UTF-8 编译

**现象**

编 Project02 时刷出成片警告（其它工程没有）：

```
warning C4828: The file contains a character starting at offset 0x1a7 that is illegal
in the current source character set (codepage 65001).
```

用严格 UTF-8 解码该文件会在第 422 字节 `0xBE` 处失败。

**根因**

`Project02/src/main.cpp` 存的是 **GBK/ANSI** 编码（中文注释「均为真 / 均为假」是 GBK 双字节），
而 VS 工程按 `/utf-8`（codepage 65001）编译，字节序列在 UTF-8 里非法 → 每个非法字符报一次 C4828。
这类问题不影响其它工程，因为其它 `main.cpp` 的注释要么是纯英文，要么本来就是 UTF-8。

**修法**

把该文件另存为 **UTF-8 无 BOM**（PowerShell）：

```powershell
$p = 'Project02\src\main.cpp'
$txt = [IO.File]::ReadAllText($p, [Text.Encoding]::GetEncoding(936))   # 先按 GBK 正确读出来
[IO.File]::WriteAllText($p, $txt, (New-Object System.Text.UTF8Encoding($false)))
```

**边界**

- 必须**先按正确编码读、再按 UTF-8 写**。直接 `Get-Content` 转存会把中文变成乱码且不可逆。
- 如果团队决定全工程统一用 GBK，那就该去掉 `/utf-8` 编译选项——**不要一半 UTF-8 一半 GBK**，那是最难查的状态。
- 本仓库的 `.ps1` 也有同样的历史坑（无 BOM 会被 PS 5.1 按 GBK 解析导致中文报错），但那是另一个问题的另一个修法（存成带 BOM）。

---

## EX-016｜`GenerateWIN.bat` 末尾的 `pause` 会卡死自动化

**现象**

在脚本里调用 `Scripts\GenerateWIN.bat` 生成工程时，命令**永不返回**，CI/批处理挂住。

**根因**

该文件全文只有五行，最后一行是 `pause`：

```bat
@echo off
pushd ..
Scripts\Premake\premake5.exe --file=Build.lua vs2022
popd
pause
```

`pause` 在交互终端里是"按任意键继续"，在非交互管道里就变成**等待一个永远不会到来的按键**。

**修法**

自动化里**不要调这个 .bat**，直接调它内部那条命令：

```powershell
& '.\Scripts\premake\premake5.exe' --file=Build.lua vs2022
```

（注意目录名实际是 `Scripts\premake`，`.bat` 里写的 `Scripts\Premake` 只因为 Windows 大小写不敏感才没报错。Linux/macOS 上照抄会失败。）

**边界**

- 人在 IDE 里双击运行时，`pause` 是好设计（能看见结果），不要为了自动化删掉它。
- 真正跨平台的写法是提供一个不带 `pause` 的 `GenerateWIN.ps1`，而不是改 `.bat`。

---

## EX-017｜MSBuild 不在 PATH，自动构建要用 vswhere 定位

**现象**

`msbuild RestArtProjectA.sln` 直接报"不是内部或外部命令"；但机器上确实装了 Visual Studio。

**根因**

VS 的 MSBuild 不写进系统 PATH（只有打开 "Developer Command Prompt" 时临时注入）。
本机实测：`vswhere` 报告安装路径 `C:\Program Files\Microsoft Visual Studio\18\Community`、
产品版本 `22.3.2`（注意目录名是 `18` 而不是 `2022`，按目录名硬编码会找错）。

**修法**

用 `vswhere` 查询，不要硬编码路径：

```powershell
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$msbuild = & $vswhere -latest -products * `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1

& $msbuild 'RestArtProjectA.sln' /p:Configuration=Release /p:Platform=x64 /m /nologo /v:minimal
```

**边界**

- `-requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64` 是关键：只装 VS 没装 C++ 工作负载时，`-latest` 也会返回一个没有 MSBuild 的实例。
- 版本目录名（`18` / `2022`）会随 VS 发布变化，任何写死目录名的脚本都会在下次大版本升级时失效。

---

## EX-018｜生成与构建不会污染仓库（反直觉）

**现象**

担心 `premake5`、MSBuild 会在仓库里留下 `.sln`、`*.vcxproj`、`bin/`、`*.exe`，
做完一次完整构建后 `git status` 应该是脏的——**实测却是干净的**。

**根因**

`.gitignore` 已经把这几类全部覆盖：

```
.vs/        Binaries/   bin/        settings/
*.vcxproj   *.vcxproj.user  *.vcxproj.filters  *.sln
*.lib       *.pdb       *.obj      *.exe
!Scripts/premake
```

其中 `settings/` 被忽略是因为 premake 把 11 个 `.vcxproj` 全生成在那个目录里；
`!Scripts/premake` 是唯一的反向例外，用来保住仓库自带的 `premake5.exe`。

**修法**

正常构建即可，无需额外清理：

```powershell
& '.\Scripts\premake\premake5.exe' --file=Build.lua vs2022
& $msbuild 'RestArtProjectA.sln' /p:Configuration=Release /p:Platform=x64 /m
git status --porcelain      # 预期为空
```

产物落在 `bin\windows-x86_64\Release\*.exe`，同样被忽略。

**边界**

- 这条只对**当前 `.gitignore`** 成立。一旦有人新增生成目录（比如把中间文件改到 `build/`），必须同步补规则，否则第一次 `git add .` 就会把几百 MB 二进制提交进去。
- 忽略 ≠ 干净：`bin/` 里的可执行文件会一直躺在磁盘上，需要清理时得显式删。
