# Notepad - Esay

一个简单的命令行文本编辑器，支持多种文件操作功能。

## 功能特性

- 查看文件内容
- 编辑文件特定行
- 创建新文件
- 保存文本到文件
- 无标题文件编辑
- 多语言支持（中英文）

## 使用方法

### 基本命令

```
Notepad-Esay.exe [command] [filename] [line_number] [type] [content]
```

### 命令说明

- `view <filename>` - 显示文件内容
- `edit <filename>` - 打开并显示文件
- `edit <filename> <line> <type> <content>` - 编辑文件中的特定行
- `create <filename> [content]` - 创建带可选初始内容的新文件
- `untitled` - 创建内存中的无标题文件
- `save <filename>` - 将标准输入的文本保存到文件
- `language <ch/en>` - 在中文和英文之间切换语言
- `help, -h, --help` - 显示帮助信息

### 编辑类型

- `add` - 在指定行末尾添加内容
- `edit` - 替换指定行的整个内容
- `ledit` - 在行中的特定位置插入内容
  - 用法: `edit <filename> <line> ledit <position> <content>`

## 示例

```bash
# 查看文件内容
Notepad-Esay.exe view myfile.txt

# 编辑文件
Notepad-Esay.exe edit myfile.txt

# 编辑第3行的内容
Notepad-Esay.exe edit myfile.txt 3 edit "New content for line 3"

# 在第5行末尾添加内容
Notepad-Esay.exe edit myfile.txt 5 add " Additional content"

# 在第2行的第5个字符位置插入内容
Notepad-Esay.exe edit myfile.txt 2 ledit 5 "inserted"

# 创建新文件
Notepad-Esay.exe create myfile.txt

# 创建带初始内容的文件
Notepad-Esay.exe create myfile.txt "Initial content"

# 创建无标题文件
Notepad-Esay.exe untitled

# 切换语言为中文
Notepad-Esay.exe language ch

# 切换语言为英文
Notepad-Esay.exe language en

# 保存文本到文件
Notepad-Esay.exe save myfile.txt
```

## 编译

使用Visual Studio或g++编译：

```bash
g++ -o Notepad-Esay.exe Notepad-Esay.cpp
```

## 系统要求

- Windows操作系统
- 支持C++11标准的编译器