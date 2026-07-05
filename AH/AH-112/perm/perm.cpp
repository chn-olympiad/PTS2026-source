#include "perm.h"
// #include <iostream>

void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    const int LEN = 3e4 + 5;
    int a[LEN], result[LEN], count[LEN], flag[LEN];
    std::vector<int> arr;

    arr.clear();
    for (int i = 0; i <= n; i++) count[i] = 0, a[i] = 0, result[i] = 0, flag[i] = 0;

    for (int i = 1; i < n; i++)
    {
        int x = query(0, i - 1);
        for (int j = 1; j <= i; j++)
        {
            if (a[j] == x)
                a[j]++;
        }
        for (int j = i + 1; j <= n; j++)
            a[j] = std::max(a[j], x);
    }
    for (int i = 1; i <= n; i++)
        flag[a[i]]++;
    for (int i = n; i > 1; i--)
    {
        int x = query(i - 1, n - 1);

        for (int j = 1; j < i; j++)
            a[j] = std::max(a[j], x);
        for (int j = i; j <= n; j++)
            if (a[j] == x)
            {
                a[j]++;
                while (flag[a[j]] == 1)
                    a[j]++;
            }
    }

    for (int i = 1; i <= n; i++)
    {
        int p = 1, maxx = -1, c;
        for (int j = 1; j <= n; j++)
            if (a[j] > maxx)
            {
                maxx = a[j];
                p = j;
            }
        c = a[p];
        while (count[c] != 0)
            c++;
        result[p] = c;
        count[c] = 1;
        a[p] = -1;
    }

    for (int i = 1; i <= n; i++)
        arr.push_back(result[i]);
    return arr;
}
/*
12:34 好吧，应该没戏了
10 下面都有数据不过。。。
字典序最小的是
```
0 1
10
1 3 4 0 2 5 6 7 8 9
```
附生成全排列的 cpp...
```
#include <bits/stdc++.h>
using namespace std;
int main()
{
    cout << 0 << " " << 3628800 << "\n";
    int count = 0;
    for (int a = 0; a <= 9; a++)
        for (int b = 0; b <= 9; b++)
            if (b != a)
                for (int c = 0; c <= 9; c++)
                    if (c != a && c != b)
                        for (int d = 0; d <= 9; d++)
                            if (d != a && d != b && d != c)
                                for (int e = 0; e <= 9; e++)
                                    if (e != a && e != b && e != c && e != d)
                                        for (int f = 0; f <= 9; f++)
                                            if (f != a && f != b && f != c && f != d && f != e)
                                                for (int g = 0; g <= 9; g++)
                                                    if (g != a && g != b && g != c && g != d && g != e && g != f)
                                                        for (int h = 0; h <= 9; h++)
                                                            if (h != a && h != b && h != c && h != d && h != e && h != f && h != g)
                                                                for (int i = 0; i <= 9; i++)
                                                                    if (i != a && i != b && i != c && i != d && i != e && i != f && i != g && i != h)
                                                                        for (int j = 0; j <= 9; j++)
                                                                            if (j != a && j != b && j != c && j != d && j != e && j != f && j != g && j != h && j != i)
                                                                            {
                                                                                count++;
                                                                                cout << count << "  ";
                                                                                cout << 10 << "\n" << a << " " << b << " " << c << " " << d << " " << e << " " << f << " " << g << " " << h << " " << i << " " << j <<"\n";
                                                                            }
    return 0;
}
```
颓了
还有评测脚本 judge.sh
```
g++ grader.cpp perm.cpp -o perm.exe -std=gnu++14 -O2 -static -Wall && \
for i in *.in; do
    echo testing ${i%.in}...
    ./perm.exe < $i > ${i%.in}.out
    diff -Z ${i%.in}.ans ${i%.in}.out
done
```
运行：
```
bash judge.sh
```
蓝瘦

VSCode 对于大文件优化是真绝
考场上都有好几个死机的了
感觉是用文本编辑器打开大文件了
我这 100 多 MB 的输入文件和 60 多 MB 的输入文件 VSCode 都能应付过来
吓到我了
*/
/*
12:56 继续堆料
先备份
```
#include "perm.h"
#include <iostream>

void init(int c, int t)
{
    // std::cout<<t<<"\n";
    return;
}
std::vector<int> perm(int n)
{
    const int LEN = 3e4 + 5;
    int a[LEN], result[LEN], count[LEN];
    std::vector<int> arr;

    arr.clear();
    for (int i = 0; i <= n; i++) count[i] = 0, a[i] = 0, result[i] = 0;

    for (int i = 1; i < n; i++)
    {
        std::cout << "i = " << i << "\n";
        for (int i = 1; i <= n; i++)
            std::cout << a[i] << " ";
        std::cout << "\n";

        int x = query(0, i - 1);
        std::cout << "x = " << x << "\n";
        for (int j = 1; j <= i; j++)
        {
            std::cout << "    j = " << j << "\n";
            if (a[j] == x)
                a[j]++;
        }
        for (int j = i + 1; j <= n; j++)
            a[j] = std::max(a[j], x);
    }

    for (int i = 1; i <= n; i++)
        std::cout << a[i] << " ";
    std::cout << "\n";

    for (int i = n; i > 1; i--)
    {
        int x = query(i - 1, n - 1);

        // std::cout << "i = " << i << "\n";
        // for (int i = 1; i <= n; i++)
        //     std::cout << a[i] << " ";
        // std::cout << "\n";
        // std::cout << "x = " << x << "\n";

        for (int j = 1; j < i; j++)
            a[j] = std::max(a[j], x);
        for (int j = i; j <= n; j++)
            if (a[j] == x)
                a[j]++;
    }

    for (int i = 1; i <= n; i++)
        std::cout << a[i] << " ";
    std::cout << "\n";

    for (int i = 1; i <= n; i++)
    {
        int p = 1, maxx = -1, c;
        for (int j = 1; j <= n; j++)
            if (a[j] > maxx)
            {
                maxx = a[j];
                p = j;
            }
        c = a[p];
        while (count[c] != 0)
            c++;
        // std::cout << p << " " << c << "\n";
        result[p] = c;
        count[c] = 1;
        a[p] = -1;
    }
    for (int i = 1; i <= n; i++)
        arr.push_back(result[i]);

    for (int i = 1; i <= n; i++)
        std::cout << result[i] << " ";
    std::cout << "\n";
    // for (int i = 1; i <= n; i++)
    //     std::cout << a[i] << " ";
    // std::cout << "\n\n";
    // for (int i : arr)
    //     std::cout << arr[i] << " ";
    // std::cout << "\n";
    return arr;
}
```
*/
/*
13:08
豆豆豆豆豆
n=10 的全排列过了！！！！
希望 n=100 不会有问题，n=100 的样例能过
样例好小
qwq
应该是...
35pts...
吧？
备份一下把注释什么的删一删
```#include "perm.h"
#include <iostream>

void init(int c, int t)
{
    // std::cout<<t<<"\n";
    return;
}
std::vector<int> perm(int n)
{
    const int LEN = 3e4 + 5;
    int a[LEN], result[LEN], count[LEN], flag[LEN];
    std::vector<int> arr;

    arr.clear();
    for (int i = 0; i <= n; i++) count[i] = 0, a[i] = 0, result[i] = 0, flag[i] = 0;

    for (int i = 1; i < n; i++)
    {
        // std::cout << "i = " << i << "\n";
        // for (int i = 1; i <= n; i++)
        //     std::cout << a[i] << " ";
        // std::cout << "\n";

        int x = query(0, i - 1);
        // std::cout << "x = " << x << "\n";
        for (int j = 1; j <= i; j++)
        {
            // std::cout << "    j = " << j << "\n";
            if (a[j] == x)
                a[j]++;
        }
        for (int j = i + 1; j <= n; j++)
            a[j] = std::max(a[j], x);
    }

    for (int i = 1; i <= n; i++)
        flag[a[i]]++;
    // for (int i = 1; i <= n; i++)
        // std::cout << flag[i] << " ";
    // std::cout << "\n\n";

    
    // for (int i = 1; i <= n; i++)
    //     std::cout << a[i] << " ";
    // std::cout << "\n";

    for (int i = n; i > 1; i--)
    {
        int x = query(i - 1, n - 1);

        // std::cout << "i = " << i << "\n";
        // for (int i = 1; i <= n; i++)
        //     std::cout << a[i] << " ";
        // std::cout << "\n";
        // std::cout << "x = " << x << "\n";

        for (int j = 1; j < i; j++)
            a[j] = std::max(a[j], x);
        for (int j = i; j <= n; j++)
            if (a[j] == x)
            {
                a[j]++;
                while (flag[a[j]] == 1)
                    a[j]++;
            }
    }

    // for (int i = 1; i <= n; i++)
    //     std::cout << a[i] << " ";
    // std::cout << "\n";

    for (int i = 1; i <= n; i++)
    {
        int p = 1, maxx = -1, c;
        for (int j = 1; j <= n; j++)
            if (a[j] > maxx)
            {
                maxx = a[j];
                p = j;
            }
        c = a[p];
        while (count[c] != 0)
            c++;
        // std::cout << p << " " << c << "\n";
        result[p] = c;
        count[c] = 1;
        a[p] = -1;
    }
    for (int i = 1; i <= n; i++)
        arr.push_back(result[i]);

    // for (int i = 1; i <= n; i++)
    //     std::cout << result[i] << " ";
    // std::cout << "\n";
    // for (int i = 1; i <= n; i++)
    //     std::cout << a[i] << " ";
    // std::cout << "\n\n";
    // for (int i : arr)
    //     std::cout << arr[i] << " ";
    // std::cout << "\n";
    return arr;
}
```
*/
/*
13:19
等等等等等等等，时限 2s？
13:20
延长 15 min？？
啊不管了
时限 2s，正常机器 1s 3e8 ~ 5e8，2s 就是 6e8 ~ 1e9，我的是 O(n^2)，也就是 9e8
wow，会不会有希望冲击下后面的测试点
少爷机发力谢谢 qwq 之前哪次省选说用老爷机来着
求求了 qwq
Orz
*/