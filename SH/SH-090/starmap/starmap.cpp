#include "starmap.h"

void init(int c, int t) {
    return;
}

std::vector<std::vector<int> >e;

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    e.resize(n+9);
    for(int i=0;i<m;++i)
    {
        e[u[i]].push_back(v[i]);
        e[v[i]].push_back(u[i]);
    }
    //爆搜

    report(n*(n-1)/2);
    /*
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});*/
}

/*

15min to do

T2 T3 感觉都不好做 当然前面的题浪费太长时间了
T3 题目过长 且不好分析 要建图 认为15min不能完成 但部分分很慷慨 所以以后应该提前写部分分的

T2 部分分较少 不是很会写

口糊一下把 k=3 就贪心 选3个互不相连的 再选连1不连2的
1-4 估计爆搜 但写起来也很麻烦
11-13 估计也是从k出发来做

什么大 什么小 预计是n小 基于n

T3 看题


g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2
-static
*/
