#include "perm.h"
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
inline int qry(vector<int> v,int l,int r,int n)
{
    vector<bool> flag(n);
    for(int i = l;i <= r;i++)   flag[v[i]] = true;
    for(int i = 0;i <= n;i++)
        if(!flag[i])    return i;
    return -1;
}
inline int randint(int l,int r) { return rand() % (r - l + 1) + l; }
inline void random(vector<int> &v,int l,int r)
{
    int n = v.size();
    int times = rand() % n + 1,x,y,tmp;
    while(times--)
    {
        x = randint(l,r),y = randint(l,r);
        tmp = v[x]; v[x] = v[y]; v[y] = tmp;
    }
}
vector<int> perm(int n)
{
    if(cid == 1 || cid == 2 || cid == 3 || cid == 13 || cid == 14)
    {
        vector<vector<int> > mex(n,vector<int>(n));
        for(int l = 0;l < n;l++)
            for(int r = l + 1;r < n;r++)
                mex[l][r] = query(l,r);
        vector<int> v(n);
        v[n - 1] = mex[0][n - 2];
        v[0] = mex[1][n - 1];
        vector<int> lst;
        for(int i = 0;i < n;i++)
            if(i != mex[0][n - 2] && i != mex[1][n - 1])  lst.push_back(i);
        for(int i = 1;i <= n - 2;i++)   v[i] = lst[i - 1];
        srand(time(0));
        while(true)
        {
            random(v,1,n - 2);
            bool flag = true;
            for(int l = 0;l < n && flag;l++)
                for(int r = l + 1;r < n && flag;r++)
                    if(mex[l][r] != qry(v,l,r,n)) { flag = false; break; }
            if(flag)    return v;
        }
    }
    if(cid == 9 || cid == 10)
    {
        vector<int> v = {0};
        vector<int> mex = {1};
        for(int l = 0,r = 1;r < n;r++)  mex.push_back(query(l,r));
        for(int i = 1;i < mex.size();i++)
            if(mex[i] == mex[i - 1])    v.push_back(-1);
            else    v.push_back(mex[i - 1]);
        vector<bool> flag(n);
        for(int i = 0;i < n;i++)
            if(v[i] != -1)  flag[v[i]] = true;
        vector<int> lst;
        for(int i = 0;i < n;i++)
            if(!flag[i])    lst.push_back(i);
        for(int i = 0;i < n;i++)
            if(v[i] == -1)  v[i] = lst.back(),lst.pop_back();
        return v;
    }
    return vector<int>();
}