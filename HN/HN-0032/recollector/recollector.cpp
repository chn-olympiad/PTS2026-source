#include<bits/stdc++.h>
using namespace std;
using ld = long double;
using ll = long long;
const ll modp = 998244353;
const int maxn = 5000 + 10;
int c, t;
int n, tsize[maxn + 1];
vector<int>g[maxn + 1];
ll l[maxn + 1], ans, pcl[maxn + 1]; // pcl v 父亲不选择 v 为重儿子的概率
void getsize_dfs(int u, int f)
{
    tsize[u] = 1;
    for(int v : g[u])
    {
        if(v == f)
            continue;
        getsize_dfs(v, u);
        tsize[u] += tsize[v];
    }
}
ll inv(ll x)
{
    ll res = 1, p = modp - 2;
    while(p)
    {
        if(p & 1)(res *= x) %= modp;
        (x *= x) %= modp;
        p >>= 1;
    }
    return res;
}
/*
似乎可以当数数题做（思考）
但不会转化
*/
/*
int dep[maxn + 1] = {0, 1}, mxdep[maxn + 1]; // dep[1] = 1，多测不会变
ll l_equal[maxn + 1][maxn + 1]; // u 向下面重链长为 x 的方案数
ll tr_fangan[maxn + 1]; // u 子树链剖分方案数
void tree_dp(int u, int f)
{
    mxdep[u] = dep[u];
    tr_fangan[u] = g[u].size(); // 儿子数
    l_equal[u][1] = (g[u].empty()); // 只有在没儿子的情况下
    for(int v : g[u])
    {
        if(v == f)
            continue;
        dep[v] = dep[u] + 1;
        tree_dp(v, u);
        mxdep[u] = max(mxdep[u], mxdep[v]);
        (tr_fangan[u] *= tr_fangan[v]) %= modp;
        for(int i = dep[v]; i <= mxdep[v]; i++) // 重链最下面那个点的深度
        {
            (l_equal[u][i - dep[u] + 1] += l_equal[v][i - dep[v] + 1]) %= modp;
        }
    }
    l_equal[u][1] = (g[u].empty());
    if(tr_fangan[u] = 0)
        tr_fangan[u] = 1;
}
ll zl[maxn + 1];
void get_pcl() // 求所有点 u 儿子 v 被选为重儿子的概率
{
    ll lv_sum = 0;
    for(int u = 1; u <= n; u++)
    {
        for(int v : g[u])
        {
            zl[v] = 0;
            for(int i = dep[v]; i <= mxdep[v]; i++)
            {
                zl[v] += l_equal[v][i - dep[v] + 1] * (i - dep[v] + 1) % modp;
                zl[v] %= modp;
            }
            lv_sum += zl[v];
        }
        auto inv_lv_sum = inv(lv_sum);
        for(int v : g[u])
        {
            pcl[v] = zl[v] * inv_lv_sum % modp;
        }
    }
} // 根节点无贡献，因此无需特判

数数做法似乎也不行

*/
void l_dfs(int u, int f)
{
    ll lv_sum = 0;
    for(int v : g[u])
    {
        if(v == f)
            continue;
        l_dfs(v, u);
        lv_sum += l[v];
    }
    l[u] = 1; // u 点对自身的贡献
    if(lv_sum != 0)
    {
        auto inv_lv_sum = inv(lv_sum);
        for(int v : g[u])
        {
            if(v == f)
                continue;
            pcl[v] = l[v] * inv_lv_sum % modp; // 选择 v 为重边的概率
            l[u] += pcl[v] * l[v] % modp;
            l[u] %= modp;
            #ifdef debug
            cout << v << ' ' << pcl[v] << endl;
            #endif
        }
    }
    #ifdef debug
    cout << "l[" << u << "]=" << l[u] << endl;
    #endif
}
int solve()
{
    ans = 0;
    cin >> n;
    for(int i = 1; i <= n; i++)
        g[i].clear(), l[i] = 0, tsize[i] = 0, pcl[i] = 0;
    for(int u, v, i = 1; i < n; i++)
    {
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    getsize_dfs(1, 0);
    l_dfs(1, 0);
    /*
    tree_dp(1, 0);
    get_pcl();
    */
    for(int v = 2; v <= n; v++)
    {
        auto zzz = ((1 - pcl[v]) % modp + modp) % modp * tsize[v] % modp;
        #ifdef debug
        cout << v << " " << tsize[v] << " * (1 - " << pcl[v] << ") = " << zzz << endl;
        #endif
        (ans += zzz) %= modp;
    }
    cout << ans << endl;
    return 0;
}
int main()
{
    #ifndef ONLINE_JUDGE
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    #endif
    cin >> c >> t;
    while(t--)
        solve();
    return 0;
}
/*
下考就去找阿毛面积/bx

不知道有没有人能看到：
关注 clx201022 喵，关注 clx201022 谢谢喵

再重新梳理一编思路
$ans = \sum_v{size_vP(Q_{v})}$

$Q_v$ 为所有满足 v 上面那条为轻边的样本点的事件。

$\sum_{\omega} P(\omega)$

可以设 $\Omega_u$ 为 $u$ 子树剖分的样本空间
则一个样本点 $\omega{u}$ 为若干个 $\Omega_v,v\in son_u$ 的样本点 $\omega_v$ 组合起来

*/
/*
引流标签：int mian 

//freopen
// freopen

clx201022
我常常追忆过去，后面忘了

考前因为塔二发售所以醋包饺子概率期望战未来结果真战到了
感觉不如 X 药旋风斩
感觉不如 X 药旋风斩

我说别带
别带

回响偏差了
偏差了

不过还是不会做（喜）

总之没开辉眼
没开辉眼

感觉要被大调茶了(悲)

写暴戾语言会被抓那写瑟瑟语言呢（思考）
感觉你是那种省选前一天还在玩塔 2 的人

1. 首先应该是要有个样本空间的
2. 这个样本点就是所有重链划分的一个组合
3. 概率函数就是要根据题意去算。
4. 随机变量 X 是从样本点到 R 的一个函数
5. X_u = \sum_{e\in u\to 1} Y_e
6. Y_e 是 e 这条边是轻边的一个随机变量
7. 答案 E[\sum_{u}X_u=\sum_V size_{V} E[Y_V]]
8. 总之就是按边统计贡献，乘上依托 size

nm条半天条不出来红了
早知道留在家打塔二了
这么长时间都够我集宝打到二层了
猎豹都够我爬完10次塔了qaq

果然塔2首发应该选择塔2而不是省选对马。。。。。

13：28 补
数数做法和概率直接算都没过
难点主要在这个树他剖分样本点不是随机取
而是用依托东西算出来的
*/

/*
实数版本，调试用
ld inv(ld x)
{
    return 1 / x;
}
void l_dfs(int u, int f)
{
    tsize[u] = 1;
    ld lv_sum = 0, lv2_sum = 0;
    for(int v : g[u])
    {
        if(v == f)
            continue;
        l_dfs(v, u);
        tsize[u] += tsize[v];
        lv2_sum += mysqr(l[v]);
        lv_sum += l[v];
    }
    if(lv_sum != 0)
    {
        auto inv_lv_sum = inv(lv_sum);
        for(int v : g[u])
        {
            if(v == f)
                continue;
            npcl[v] = (lv_sum - l[v]) * inv_lv_sum;
            cout << v << ' ' << npcl[v] << endl;
        }
        l[u] = 1 + (lv2_sum * inv_lv_sum);
    }
    else
        l[u] = 1;
    cout << "l[" << u << "]=" << l[u] << endl;
}
*/

// 如果你时间有多，应当马上花费88￥购买 Slay the Spire 2，点击单人游戏，选择第一个角色，开始，跳过教程，右上角放弃，重复四次，直到选择最后一个角色：故障机器人
