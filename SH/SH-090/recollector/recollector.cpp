#include<bits/stdc++.h>
#include<bits/extc++.h>
#define make_pair mp

using namespace std;

typedef long long ll;

const ll maxn = 5009;
const ll MOD = 998244353;

int fa[maxn];
ll inv[maxn];
ll ans;

int c,t,n;
vector<vector<int> >e;


ll posi=1; int hv[maxn],ttlen[maxn],len[maxn],sz[maxn]; //sz 这个点-上面的边 要算几次  // solveBF 1

void buildInv()
{
    inv[1]=1;
    for(ll i=2;i<=5005;++i)
    {
        inv[i]= MOD- (MOD/i)*inv[MOD%i]%MOD;
    }
    return ;
}

void readin()
{
    e.resize(n+9);

    int u,v;
    for(int i=1;i<=n-1;++i)
    {
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
}

void solveA()
{
    cout<<0<<endl;
}

////////////////////////////////////////////////////////// solveBF 1

void dfs1(int u) // get fa[] times[]
{
    for(auto v:e[u])
    {
        if(v==fa[u])continue;
        fa[v]=u;

        dfs1(v);

        sz[u]+=sz[v];
    }
    ++sz[u];

    return ;
}

void dfs2(int u) //get len[] according to hvy[]
{
    if(e[u].size()==1&&u!=1)
    {
        len[u]=1;
        return ;
    }

    for(auto v:e[u])
    {
        if(v==fa[u])continue;
        dfs2(v);
        if(v==hv[u])
            len[u]=len[v]+1;
        ttlen[u]+=len[v];
    }

    return ;
}

void cal_p() //cal possibility
{
    for(int u=1;u<=n;++u)
    {
        if(e[u].size()==1&&u!=1) continue;
        // posi = posi * ( len[hv[u]] / ttlen[u] )
        posi= (ll)posi* len[hv[u]] %MOD *inv[ttlen[u]] %MOD ;
    }
}

void dfs3(int u)
{
    if(hv[fa[u]]!=u&&u!=1) //自己是轻的 才加 不要稿反了！
    {
        ans=(ans+ ( posi*sz[u] %MOD ) )%MOD;
        //printf("u %d sz %d add %lld \n",u,sz[u],( posi*sz[u] %MOD ) );
    }

    for(auto v:e[u])
    {
        if(v==fa[u])continue;
        dfs3(v);
    }
    return ;
}

//ll temp=1;
void cal()
{
    dfs2(1); // get len[]

    posi=1;
    cal_p();

    //temp+=posi;
    //ll nowans=ans;
    dfs3(1); // get ans
    //nowans=((ans-nowans)+MOD)%MOD;
    //cout<<posi<<" "<<nowans<<endl;
}

void init2()
{
    posi=1;

    for(int i=0;i<=n+1;++i)
    {
        len[i]=0;
        ttlen[i]=0;
    }
}

void dfs_cho(int u) //choose hvy
{
    // u choose hvy

    if(u==n+1)
    {
        init2();
        cal();
        return ;
    }

    if(e[u].size()==1&&u!=1) //leaf
    {
        dfs_cho(u+1);
        return ;
    }

    for(auto v:e[u])
    {
        if(v==fa[u])continue;
        hv[u]=v;
        dfs_cho(u+1);
    }

    return ;
}

void solveBF()
{
    fa[1]=0;
    dfs1(1); //get fa[]

    dfs_cho(1);

    //cout<<temp%MOD<<endl;
    cout<<ans<<endl;
}

void solve()
{

}

////////////////////////////////////////////////////////// solveBF 2

/*
ll prop[5009][5009];
ll mxlen[5009];
void dfs(int u,int fa) //
{
    if(e[u].size()==1)
        return ;
    for(auto v:e[u])
    {
        if(v==fa) continue;
        for(int len=1;len<=mxlen[v];++len)
        {
            ll &nowp = prop[v][len];
            prop[u][len+1]= 1;
        }
    }
}
void solve1()
{
    dfs(1,0);
}
*/

void init()
{
    //                                all
    e.clear();
    ans=0;

    /*                              solveBF 2
    for(int i=0;i<=n+1;++i)
    for(int j=0;j<=n+1;++j)
        prop[i][j]=0;

    for(int i=0;i<=n+1;++i)
        mxlen[i]=0;
    */

    //                              solveBF 1
    posi=1;

    for(int i=0;i<=n+1;++i)
    {
        fa[i]=0;
        hv[i]=0;
        sz[i]=0;
    }

    return ;
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    buildInv();
    cin>>c>>t;

    while(t--)
    {
        cin>>n;
        init();
        readin();

        if(c==6||c==7)
        {
            solveA();
        }
        else if(n<=20 || c==11||c==12)
        {
            solveBF();
        }
        else
        {
            solve();
        }
    }

    return 0;
}

/*
    0.5：熟悉打开整理了系统，调整设置与调试参数，时间花的多了一点
        理解题目，作了A
    1.5: （下面初步想法2.1）按dfs顺序思考了，但是发现儿子有很多可能性 多个儿子决定当前点可能性，决策太多可能性太多 且不会怎么合并
    2.0：转变思路了 思考直接暴力枚举重儿子 计算对应情况概率
    3.0: 写；暴力思路2.2用了很久 操作复杂 想不到好的办法 设计的也不明确 打代码时间长 花了1h
        调试 发现问题 possi计算有误
        发现 计算答案重复算了（之前想着每条边算一次，结果dfs下放一直算）
        发现有一个数据错了 原因是我用e[u].size==1判 会导致如果根只有一个儿子会出问题
    3.5: 暴力通过了 开始思考优化
        思考 慢在哪里 可以存什么信息 慢在重复计算的信息概率？有道理 很多都重复算了 我只想要每个点是重儿子的概率 但是计算儿子长度和进行配对计算概率浪费了大量时间

    temp: 想总结的是 1 卡一道题太久 2 结合佯例理解后 发现佯例太监单看不出东西 自己暴力思路不好实现花费大量时间 因为遇到难点 枚举与计算难点等 应该分段写好检验的
                   3 自己比较好的思路又遇到难点 我可以记录下面的概率 但是多个儿子的拼接配对太难 能理解大概意思与优化方向 比如给到提示路径 但是不会做
                   4 算了 打算看看后面题目 回去在补题 至少来过了  6 记录 在纸上想法与草稿太多 到后面不好看 而且思路越来越乱 感觉走不通 说明自己没这个能力
    思路：

    1.怎么暴力？
    2.算法 dfs 从上往下 发现当前点决策跟各儿子长度有关（决定自己长度）当前点决定各儿子当重儿子概率

        2.1 初步想法 下面儿子各自存 多大概率有多长 记录或向上返回 prop[v][l]代表v长度为l概率

            当前点一个一个加加入儿子 原先概率称上新儿子的决策

            感觉难点：新儿子一个一个很难写 目前写不出来决策 并且很慢 每个点都是平方级别

        2.2 没想法 转变思路 先选重儿子在算概率？ 可以作为暴力方法 也许可行
            枚举重儿子，现知道每个点len[u] 可以计算当前情况概率 再进行答案统计

        2.3 绞尽脑汁 想的有点累 可能还是平时题目做得太少 没有系统的思路

        2.4 怀疑是树上dp但是不会写


*/
