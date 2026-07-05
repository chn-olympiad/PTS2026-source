#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m;
bool leaf[N];//标记叶节点
int f[N];
vector <int> e[N];

//特殊性质A
int fA(int x,int y,int root)
{
    //所有节点指向中间节点
    if(x==root)
    {
        if(y==x)
            return 1;
        else
            return 2;
    }
    //所有其他节点通过中间节点指向最终设备
    else
    {
        if(y==x)
            return 1;
        else if(y==root)
            return 2;
        else
            return 3;
    }
}
void solveA(int root)
{
    cin>>m;
    while(m--)
    {
        int s,t,Ox,Oy,r;
        cin>>s>>t>>Ox>>Oy>>r;
        vector <int> X,Y;//节点集合
        if(Ox==0)
            X.push_back(s);
        else
        {
            X.push_back(s);
            if(s!=t)
            {
                X.push_back(t);
                if(s!=root && t!=root)
                    X.push_back(root);
            }
        }
        if(Oy==0)
            Y.push_back(t);
        else
        {
            Y.push_back(s);
            if(s!=t)
            {
                Y.push_back(t);
                if(s!=root && t!=root)
                    Y.push_back(root);
            }
        }
        int res=0;
        for(int x:X)
            for(int y:Y)
                if(fA(x,y,root)<=r)
                    res++;
        cout<<res<<endl;
    }
}

//树链剖分求路径节点
int father[N],depth[N],son[N],siz[N],idx;
int top[N];
vector <int> nodes[N];//每条重链包含哪些节点
void dfs1(int x,int fa)
{
    father[x]=fa;
    depth[x]=depth[fa]+1;
    siz[x]=1;
    for(int y:e[x])
    {
        if(y==fa)
            continue;
        dfs1(y,x);
        siz[x]+=siz[y];
        if(siz[y]>siz[son[x]])
            son[x]=y;
    }
}
void dfs2(int x,int ftop)
{
    top[x]=ftop;
    nodes[ftop].push_back(x);
    if(son[x])
        dfs2(son[x],ftop);
    for(int y:e[x])
    {
        if(y==father[x])
            continue;
        if(y==son[x])
            continue;
        dfs2(y,y);
    }
}
vector<int> query(int u,int v)//查询u--v的路径上有哪些节点
{
    vector <int> res;
    while(top[u]!=top[v])
    {
        if(depth[top[u]]<depth[top[v]])
            swap(u,v);
        for(int node:nodes[top[u]])
            res.push_back(node);
        u=father[top[u]];
    }
    if(depth[u]>depth[v])
        swap(u,v);
    for(int node:nodes[top[u]])
    {
        if(depth[node]>depth[v] || depth[node]<depth[u])//排除不在范围内的节点
            continue;
        res.push_back(node);
    }
    return res;
}
int LCA(int x,int y)
{
    while(top[x]!=top[y])
    {
        if(depth[top[x]]<depth[top[y]])
            swap(x,y);
        x=father[top[x]];
    }
    if(depth[x]>depth[y])
        swap(x,y);
    return x;
}

void calc(int root)
{
    int maxn=-1e9;
    for(int i=1;i<=n;i++)
    {
        if(leaf[i] && i!=root)
            continue;
        f[i]=depth[root]+depth[i]-2*depth[LCA(root,i)]+1;
        maxn=max(maxn,f[i]);
    }
    for(int i=1;i<=n;i++)
        if(leaf[i] && i!=root)
            f[i]=maxn+1;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    {int c;cin>>c;}
    cin>>n;
    int book[N];
    memset(book,0,sizeof book);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
        book[u]++;book[v]++;
    }

    //判断特殊性质A
    //代码块防止变量名重复
    {
        int root;//菊花图的中间节点
        bool specialA=false;//标记是否是特殊性质A
        for(int i=1;i<=n;i++)
            if(book[i]==n-1)
            {
                specialA=true;
                root=i;
                break;
            }
        if(specialA)
        {
            solveA(root);
            return 0;
        }
    }
    
    //树链剖分预处理
    dfs1(1,0);
    dfs2(1,1);
    for(int i=1;i<=n;i++)
        if(son[i]==0)//只有叶节点没有重儿子
            leaf[i]=true;

    cin>>m;
    while(m--)
    {
        int s,t,Ox,Oy,r;
        cin>>s>>t>>Ox>>Oy>>r;
        vector <int> X,Y;
        int res=0;
        if(Ox==0)
            X.push_back(s);
        else
            X=query(s,t);
        if(Oy==0)
            Y.push_back(t);
        else
            Y=query(s,t);
        if(r==1)//只有根节点可以f(root,root)=1
        {
            memset(book,0,sizeof book);
            for(int x:X)
                book[x]++;
            for(int y:Y)
                book[y]++;
            for(int i=1;i<=n;i++)
                if(book[i]==2)
                    res++;
        }
        else
        {
            for(int x:X)
            {
                memset(f,0,sizeof f);
                calc(x);//计算f值
                for(int y:Y)
                    if(f[y]<=r)
                        res++;
            }
        }
        cout<<res<<endl;
    }
    return 0;
}
