#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;         // 我说用万能头引流你耳朵龙马
static const int maxn = 500; // 细节 static 不知道有什么用但还是加上去并且不想再删掉了感觉像是偏差认知
void init(int c, int t)
{
    return;
}
bitset<maxn + 1> b[maxn + 1], z; // 对每个点记录它和其它所有星辰的光轨连接情况
int ans_cnt = 0;
vector<vector<int>> cthunlu; // 仪式
void nya(vector<int> &s)
{
    z.reset();
    for (int i : s)
        z.set(i);
    for (int i : s)
    {
        z.reset(i);
        b[i] ^= z;
        z.set(i);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    for (int i = 1; i <= n; i++)
        b[i].reset();
    cthunlu.clear();
    ans_cnt = 0;
    for (int i = 0; i < m; i++)
    {
        b[u[i]][v[i]] = 1;
        b[v[i]][u[i]] = 1;
    }
    for (int i = 1; i <= n; i++)
    {
        vector<int> zzz;
        zzz.emplace_back(i);
        for (int j = i + 1; j <= n; j++)
        {
            if (!b[i][j])
                zzz.emplace_back(j);
            if (zzz.size() == k)
            {
                nya(zzz);
                cthunlu.emplace_back(zzz);
                zzz = vector<int>(1, i);
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            ans_cnt += b[i][j];
        }
    }
    report(ans_cnt);
    for (const auto &i : cthunlu)
        invert(i);
}
/*
看上去像邻接矩阵 + 异或

仪式可以转化为原图的邻接矩阵异或上另一个矩阵
但 xor 的这个矩阵满足一定的构造条件

0 1
4 2 2 20
1 2
2 3

0 1
6 1 3 20
1 2

g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

药用 DP 做的话不会划分阶段（悲）

xor 状物，思考自反性

一个完全相同的仪式执行两次 = 没有执行
但如果变化一点点呢？

选择 s1,s2,s3,... 和 s1',s2,s3,....
相当于 s1 xor 上 s2,s3....的可达性
      s1' 也同理

推出来这个性质但还是不会做阿。。。

似乎诗歌贪心，尝试建模为网络流

不管了先敲个网络流板子再说

struct bian
{
    int v;
    unsigned limit; // 残量网络流量
    size_t fid; // ta 的反边
    bian(int vv = 0, unsigned lt = 0, size_t fi = 0) : v(vv), limit(lt), fid(fi) {}
}
unsigned dis[maxn + 1];
size_t cur[maxn + 1];
vector<bian>G[maxn + 1];
int S, T;
void add_edge(int u, int v, unsigned c)
{
    G[u].emplace_back(v, c, G[v].size());
    G[v].emplace_back(u, 0, G[u].size() - 1);
}
bool bfs()
{
    queue<int>q;
    q.push(S);
    memset(dis, -1, sizeof dis);
    memset(cur, 0, sizeof cur);
    dis[S] = 0;
    while(!q.empty())
    {
        auto u = q.front();
        q.pop();
        for(const bian &b : G[u])
        {
            if(dis[b.v] > dis[u] + 1 && b.limit)
            {
                dis[b.v] = dis[u] + 1;
                q.push(b.v);
            }
        }
    }
    return (dis[T] + 1 != 0);
}
unsigned dfs(int u, unsigned limit)
{
    unsigned flow = 0;
    if(u == T || !limit) // u == T 即到达终点 ！limit 即流量为 0
        return flow = limit;
    for(size_t i = cur[u]; i < G[u].size() && limit; i++)
    {
        cur[u] = i;
        bian &b = G[u][i];
        bian &p = G[b.v][b.fid];
        if(dis[b.v] != dis[u] + 1 || !b.limit)
            continue;
        auto k = dfs(b.v, min(limit, b.limit));
        limit -= k;
        b.limit -= k;
        flow += k;
        p.limit += k;
    }
    return flow;
}
unsigned Dinic(int S_,int T_)
{
    S = S_;
    T = T_;
    unsigned flow = 0;
    while(bfs())
    {
        flow += dfs(S, 1e9);
    }
    return flow;
}

建模不出来，摆了

线性基应该也不是

传递壁报？不及到。
*/

/*
群星归位你要jb干嘛
已升起的终将沉没，已沉没的终将升起。
我不愿去想，也不能去想。
召唤克苏鲁是吧（恼）
*/

/*
D1T1 虽然战未来但是还是没做出来
唐诗程度堪比火焰屏障X药旋风斩死在三鸟

我说别带壁垒巩固节奏
我说别带壁垒巩固节奏

会加进迷惑行为里吗/bx

写个俳句吧：
D1见阿毛
D2别拜鸭学长
会卡过河卒

最拜谢

注意到我见阿毛的时候没看到他有猫耳，
而没有猫耳的猫我只见过一种，那就是机器猫。
又注意到阿毛从来没有翻开过他的口袋。
据野史加载，公元3502年3月4日，阿毛曾亲口承认他是一只BOT。
所以你们别被阿毛骗了，其实他不是一只橙毛大狐狸也不是猫娘；
相反，他是一只从22世纪穿越回21世纪的机器猫 (OwO)!
那阿毛坏掉了不就是故障机器猫了吗 awa
那阿毛坏掉了不就是故障机器猫了 awa

3道题鏖战5小时能保证切0道感觉不如塔2能玩3个老角色加上新角色一共5个

552688，昵称应该是 clx201022，不是就别打扰了，
可能是记错 UID 了（自己 UID 都能记错的是人类马）

是故障机器人（即答）
是故障机器人（即答）
*/
