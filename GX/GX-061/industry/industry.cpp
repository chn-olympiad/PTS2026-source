#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<map>
typedef long long ll;
ll read()
{
    ll x=0,f=1;char ch=getchar();
    while(ch<48||ch>57){if(ch=='-')f=-1;ch=getchar();}
    while(48<=ch&&ch<=57){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}

inline void swap(int &x,int &y){int temp=x;x=y,y=temp;}

const int N=2e5+10;

std::vector<int> v[N];

int n,m;

int deg[N];

std::map<int,bool> mp[N];

bool check()
{
    for(int i=1;i<=n;i++)
        if(deg[i]==n-1)
            return true;

    return false;
}

namespace link{

    int fa[N],size[N],hson[N],dep[N];
    int top[N];

    void dfs(int x,int f)
    {
        fa[x]=f,dep[x]=dep[f]+1,size[x]=1,hson[x]=0;

        for(int y:v[x])
        {
            if(y==f)
                continue;

            dfs(y,x),size[x]+=size[y];

            if(size[y]>size[hson[x]])
                hson[x]=y;
        }
    }

    void dfs2(int x,int t)
    {
        top[x]=t;

        if(!hson[x])
            return;

        dfs2(hson[x],t);

        for(int y:v[x])
        {
            if(y==hson[x]||y==fa[x])
                continue;

            dfs2(y,y);
        }
    }

    void prework()
    {
        dfs(1,0);
        dfs2(1,1);
    }

    int LCA(int x,int y)
    {
        while(top[x]!=top[y])
        {
            if(dep[top[x]]<dep[top[y]])
                swap(x,y);

            x=fa[top[x]];
        }

        return dep[x]<dep[y]?x:y;
    }
}

namespace caseA{

    int fa[N],root=0;

    void dfs(int x,int f)
    {
        fa[x]=f;

        for(int y:v[x])
        {
            if(y==f)
                continue;

            dfs(y,x);
        }
    }

    void init()
    {
        for(int i=1;i<=n;i++)
            if(deg[i]==n-1)
                root=i;

        dfs(root,0);
    }

    int LCA(int x,int y)
    {
        if(x==y)
            return x;

        return root;
    }

    void solve()
    {
        ll s=read(),t=read(),o1=read(),o2=read(),r=read();

        std::vector<int> v1,v2;

        if(o1==0)
            v1.push_back(s);
        else
        {
            if(s==t)
                v1.push_back(s);
            else
            {
                if(s==root)
                    v1.push_back(t),v1.push_back(root);
                else if(t==root)
                    v1.push_back(s),v1.push_back(root);
                else
                    v1.push_back(s),v1.push_back(t),v1.push_back(root);
            }
        }

        if(o2==0)
            v2.push_back(t);
        else
        {
            if(s==t)
                v2.push_back(s);
            else
            {
                if(s==root)
                    v2.push_back(t),v2.push_back(root);
                else if(t==root)
                    v2.push_back(s),v2.push_back(root);
                else
                    v2.push_back(s),v2.push_back(t),v2.push_back(root);
            }
        }

        int ans=0;

        for(int x:v1)
            for(int y:v2)
            {
                if(x==root)
                {
                    if(y==root)//f(x,y)=1
                        ans+=(r>=1);
                    else
                        ans+=(r>=2);
                }
                else
                {
                    if(y==root)//f(x,y)=1
                        ans+=(r>=2);
                    else if(y==x)
                        ans+=(r>=1);
                    else//f(x,y)=3
                        ans+=(r>=3);
                }
            }

        printf("%d\n",ans);
    }

}

namespace caseB{//r=1

    using namespace link;

    void solve()
    {
        ll s=read(),t=read(),o1=read(),o2=read(),r=read();

        if(o1==0||o2==0)
        {
            if(o1==0&&o2==0&&s!=t)
                puts("0");
            else puts("1");

            return;
        }

        int lca=LCA(s,t);

        printf("%d\n",dep[s]+dep[t]-dep[lca]-dep[fa[lca]]);
    }

}

namespace caseC{//r=2

    using namespace link;

    void solve()
    {
        ll s=read(),t=read(),o1=read(),o2=read(),r=read();

        if(s==t)
        {
            puts("1");
            return;
        }

        if(mp[s].find(t)==mp[s].end())
        {
            puts("0");
            return;
        }

        int sz=0;

        if(dep[t]<dep[s])
        {
            sz=n-size[s];

            if(sz>size[hson[s]])
            {
                puts("1");
                return;
            }
        }
        else
        {
            if(t==hson[s])
            {
                puts("1");
                return;
            }
        }

        puts("0");
    }

}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int c=read();

    n=read();

    for(int i=1;i<=n-1;i++)
    {
        int x=read(),y=read();
        v[x].push_back(y);
        v[y].push_back(x);
        mp[x][y]=mp[y][x]=1;

        deg[x]++,deg[y]++;
    }

    link::prework();

    m=read();

    if(c==1||check())
    {
        caseA::init();

        while(m--)
            caseA::solve();

        return 0;
    }

    if(c==2)
    {
        while(m--)
            caseB::solve();

        return 0;
    }

    if(3<=c&&c<=4)
    {
        while(m--)
            caseC::solve();

        return 0;
    }

    return 0;
}
