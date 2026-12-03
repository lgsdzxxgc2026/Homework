# TASK_0 作业报告

## 遇到的困难：
1.最初没怎么看懂要求不理解该怎么做。打算了解工程原理及结构再看这个目录。了解完后重新看的目录明白要做什么。

2.查找了一下怎么证明项目名称及语言

3.不明白set(CMake_export_compile_commands_on)是什么用(后来查找到是给clangd用的)(虽然还是不怎么清楚打算做完在了解一下)

4.想直接写add_executable lanalyzer但发现会报错(找不到"point.hpp")
(后来了解到在cpp文件里会include各种.hpp头文件必须提前写出这些头文件才可以运行)

但是运行后发现依然报错在cmake ..中

5.发现target那里要放到后面
(了解到CMake 的语法规则里，“必须先创建目标，才能给目标设置属性”。add_executable 必须放在 target_include_directories 的前面。)

最后改成的这版