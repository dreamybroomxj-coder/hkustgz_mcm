**学校数学建模比赛**

map1:纯枚举100

map2:输入N，枚举1-N个的情况，试图找规律

map3:引入剪枝

map4:引入多线程

map5:加入计时器枚举输入的N，可以测试优化程度

直接用vscode的话编译的时候会把它当单线程玩XD

更方便的方法是用cmd：g++ solve.cpp -o solve -O3 -fopenmp -std=c++17