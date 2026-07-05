#include <bits/stdc++.h>
using namespace std;
#define int long long
constexpr int maxn=1e5+14;

int c;
int n;
vector<int>gra[maxn];
int m;
int siz[maxn];
int add[maxn];
vector<int>X,Y;
int rd[maxn];
int root;
int s,t,ox,oy,r;
int dep[maxn];
int fa[maxn][20];
void dfs0(int u,int p)
{
    dep[u]=dep[p]+1;
    fa[u][0]=p;
    for(int j=1; (1<<j)<dep[u]; ++j)
    {
        fa[u][j]=fa[fa[u][j-1]][j-1];
    }
    for(int v:gra[u])
    {
        if(v==p)
        {
            continue;
        }
        dfs0(v,u);
    }
}
int lca(int a,int b)
{
    if(dep[a]<dep[b])
    {
        swap(a,b);
    }
    int kk=dep[a]-dep[b];
    for(int j=19; j>=0; --j)
    {
        if(kk&(1<<j))
        {
            a=fa[a][j];
        }
    }
    if(a==b)
    {
        return a;
    }
    for(int j=19; j>=0; --j)
    {
        if(fa[a][j]!=fa[b][j])
        {
            a=fa[a][j],b=fa[b][j];
        }
    }
    return fa[a][0];
}
typedef struct ppp
{
    int id,siz;
    bool operator<(const ppp &c)const
    {
        return siz>c.siz;
    }
}ppp;
vector<ppp>tmp;
void dfs1(int u,int p)
{
    siz[u]=1;
    add[u]=0;
    for(int v:gra[u])
    {
        if(v==p)
        {
            continue;
        }
        dfs1(v,u);
        siz[u]+=add[v];
        add[u]+=add[v];
    }
    add[u]+=siz[u];
    tmp.push_back({u,siz[u]});
}
void sub1()
{
    while(m--)
    {
        scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
        if(ox==0&&oy==0)
        {
            if(s==t)
            {
                printf("1\n");
            }
            else if(s==root)
            {
                if(r>=2)
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
            else if(t==root)
            {
                if(r>=2)
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
            else
            {
                if(r>=3)
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
        }
        else if(ox==1&&oy==0)
        {
            if(t==root)
            {
                if(s==t)
                {
                    printf("1\n");
                }
                else
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else
                    {
                        printf("2\n");
                    }
                }
            }
            else
            {
                if(s==t)
                {
                    printf("1\n");
                }
                else if(s==root)
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else
                    {
                        printf("2\n");
                    }
                }
                else
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else if(r==2)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("3\n");
                    }
                }
            }
        }
        else if(ox==0&&oy==1)
        {
            if(s==root)
            {
                if(t==root)
                {
                    printf("1\n");
                }
                else
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else
                    {
                        printf("2\n");
                    }
                }
            }
            else
            {
                if(t==s)
                {
                    printf("1\n");
                }
                else if(t==root)
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else
                    {
                        printf("2\n");
                    }
                }
                else
                {
                    if(r==1)
                    {
                        printf("1\n");
                    }
                    else if(r==2)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("3\n");
                    }
                }
            }
        }
        else if(ox==1&&oy==1)
        {
            if(s==root)
            {
                if(t==root)
                {
                    printf("1\n");
                }
                else
                {
                    if(r==1)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("4\n");
                    }
                }
            }
            else
            {
                if(s==t)
                {
                    printf("1\n");
                }
                else if(t==root)
                {
                    if(r==1)
                    {
                        printf("2\n");
                    }
                    else
                    {
                        printf("4\n");
                    }
                }
                else
                {
                    if(r==1)
                    {
                        printf("3\n");
                    }
                    else if(r==2)
                    {
                        printf("7\n");
                    }
                    else
                    {
                        printf("9\n");
                    }
                }
            }
        }
    }
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%lld",&c);
    scanf("%lld",&n);
    bool juhua=0;
    for(int i=1; i<n; ++i)
    {
        int u,v;
        scanf("%lld%lld",&u,&v);
        gra[u].push_back(v);
        gra[v].push_back(u);
        ++rd[u],++rd[v];
    }
    for(int i=1; i<=n; ++i)
    {
        if(rd[i]==n-1)
        {
            juhua=1;
            root=i;
        }
    }
    scanf("%lld",&m);
    if(juhua)
    {
        sub1();
        return 0;
    }
    dfs0(1,0);
    while(m--)
    {
        scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
        if(r==1)
        {
            if(ox==0&&oy==0)
            {
                if(s==t)
                {
                    printf("1\n");
                }
                else
                {
                    printf("0\n");
                }
            }
            else if(ox==1&&oy==0)
            {
                printf("1\n");
            }
            else if(ox==0&&oy==1)
            {
                printf("1\n");
            }
            else if(ox==1&&oy==1)
            {
                int l=lca(s,t);
                int ans=dep[s]+dep[t]-dep[l]*2+1;
                printf("%lld\n",ans);
            }
            continue;
        }
        X.clear(),Y.clear();
        if(ox==0)
        {
            X.push_back(s);
        }
        else
        {
            int l=lca(s,t);
            int now=s;
            while(now!=l)
            {
                X.push_back(now);
                now=fa[now][0];
            }
            now=t;
            while(now!=l)
            {
                X.push_back(now);
                now=fa[now][0];
            }
            X.push_back(l);
        }
        if(oy==0)
        {
            Y.push_back(t);
        }
        else
        {
            int l=lca(s,t);
            int now=s;
            while(now!=l)
            {
                Y.push_back(now);
                now=fa[now][0];
            }
            now=t;
            while(now!=l)
            {
                Y.push_back(now);
                now=fa[now][0];
            }
            Y.push_back(l);
        }
        int ans=0;
        for(int x:X)
        {
            tmp.clear();
            dfs1(x,0);
            sort(tmp.begin(),tmp.end());
            for(int y:Y)
            {
                int L=0,R=n-1;
                int pos=n;
                while(L<=R)
                {
                    int mid=(L+R)>>1;
                    if(tmp[mid].siz<=siz[y])
                    {
                        pos=mid;
                        R=mid-1;
                    }
                    else
                    {
                        L=mid+1;
                    }
                }
                ans+=(pos<r);
            }
        }
        printf("%lld\n",ans);
    }

    return 0;
}

