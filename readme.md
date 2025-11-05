**学校数学建模比赛**

我们拿了二等奖，500块钱 ：）

map1:纯枚举100

map2:输入N，枚举1-N个的情况，试图找规律

map3:引入剪枝

map4:引入多线程

map5:加入计时器枚举输入的N，可以测试优化程度

直接用vscode的话编译的时候会把它当单线程玩XD

更方便的方法是用cmd：g++ map5.cpp -o amp5 -O3 -fopenmp -std=c++17

1.py:整数规划，比上面的都快

下面是题目：

Jane invites Alice and Bob to play a game for fun.

First, Alice is asked to pick an integer X1 between 1 and 100, both inclusive. Then Bob
is asked to pick another integer X2 between 1 and 100, both inclusive. X2 must be different
with X1, and X1 evenly divides X2 or X2 evenly divides X1. Next, Alice will continue to
pick an integer X3 between 1 and 100, different from X1 and X2, such that X3 evenly divides
X2 or X2 evenly divides X3. The game ends if the current player cannot find the number
satisfying these properties.

Finally, we obtain a chain of numbers, X1, X2, X3, . . ., with the following properties:
These numbers are between 1 and 100, with no repetition, such that if x and y are consecutive
numbers in the chain, then x evenly divides y or y evenly divides x.
Jane is generous enough to pay Alice a reward equal to the sum of the numbers she has
picked, that is, X1 +X3 +. . .. Same for Bob. He will receive a reward equal to X2 +X4 +. . ..
Here is an example of such a chain, with length 12:

37, 74, 2, 8, 4, 16, 48, 6, 3, 9, 27, 81.

Alice will receive a reward equal to 37 + 2 + 4 + 48 + 3 + 27, while Bob receives 74 +
8 + 16 + 6 + 9 + 81.

Suppose Alice and Bob are good friends. They aim to maximize the total reward
received. What is the chain of numbers they should choose, and what is the corresponding total reward? (10 points)
