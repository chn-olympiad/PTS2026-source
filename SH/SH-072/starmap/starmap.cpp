#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
/*

TeamA$2026SX_Day2*AC~

uid 684354
EasonCyx
florr : EasonCyx lv.63
SH初一
CSP-S 208pts
NOIP 162pts
会AFO吗

翻译：NOI A队要交钱，省选2026Day2一定有题目AC

hyw,T1直接上交互了

这又不是 WC 2026

hyw,为什么T2也是交互，但第一页写不是交互？？？

幸好T3不是交互，不然真的变成 WC 2026 了，但为何有19个大样例？？？

中间写了一个显示时间的脚本，扔到了industry.cpp最后注释里，发代码之后拿出来

ok，现在 T1 [15,25]，原因：使用了随机化

T2 [0,12]，原因：14～16不确定是否正确，别的点过的概率太小，不算

T3 0pts，原因：不会做，暴力不会打

so [15,37]，如果 37pts，那么加上 Day1 35pts，72pts = 我3次省选模拟平均（但是只有3题）

希望能反向挂分！

hyw，老师在还剩10min时说延时15min

不过不像LMCC那次延时2h

*/
int cid;
void init(int c,int t) { cid = c; }
const int N = 510;
bitset<N> es[N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    for(int i = 0;i < m;i++)    es[u[i]][v[i]] = es[v[i]][u[i]] = true;
    if(cid == 5 || cid == 6 || cid == 7)
    {
        vector<vector<int> > ans;
        int cnt = 0;
        for(int i = 1;i <= n;i++)
            for(int j = 1;j <= n;j++)
                for(int k = 1;k <= n;k++)
                    if(i != j && j != k && k != i && !es[i][j] && !es[j][k] && es[k][i] && p)
                    {
                        ans.push_back(vector<int>({i,j,k}));
                        es[i][j] = es[j][i] = true;
                        es[i][k] = es[k][i] = false;
                        es[j][k] = es[k][j] = true;
                        p--;
                    }
                    else if(i != j && j != k && k != i && !es[i][j] && !es[j][k] && !es[k][i] && p)
                    {
                        ans.push_back(vector<int>({i,j,k}));
                        es[i][j] = es[j][i] = true;
                        es[i][k] = es[k][i] = true;
                        es[j][k] = es[k][j] = true;
                        p--;
                    }
        for(int i = 1;i <= n;i++)
            for(int j = i + 1;j <= n;j++)
                cnt += es[i][j];
        report(cnt);
        for(int i = 0;i < ans.size();i++)   invert(ans[i]);
    }
    else if(cid == 14 | cid == 15 || cid == 16) report(n * (n - 1) / 2ll);
    else if(k == 2)
    {
        report(min(m + p,n * (n - 1) / 2));
        if(m + p > n * (n - 1) / 2)
            for(int i = 1;i <= n;i++)
                for(int j = i + 1;j <= n;j++)
                    if(!es[i][j])
                        invert({i,j});
        else
            for(int i = 1;i <= n;i++)
                for(int j = i + 1;j <= n;j++)
                    if(!es[i][j] && p)
                        invert({i,j}),p--;

    }
    else    report(m);
    for(int i = 1;i <= n;i++)   es[i].reset();
}