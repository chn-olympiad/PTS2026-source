#include<bits/stdc++.h>
#define DEBUG
#ifdef DEBUG
#define perr(...) fprintf(stderr,__VA_ARGS__)
#else
#define perr(...) void(0)
#endif
using namespace std;
const int mn=1e5+5;
int testc;
int n,m;
int hd[mn],to[mn<<1],nxt[mn<<1],cnt=2;
void add(int x,int y)
{
    nxt[cnt]=hd[x];
    to[cnt]=y;
    hd[x]=cnt++;
}
namespace SOL1
{
    int st[mn],tp;
    int rt=1;
    int f(int x,int y)
    {
        if(x==rt)
        {
            if(y==rt)return 1;
            return 2;
        }
        else
        {
            if(y==x)return 1;
            if(y==rt)return 2;
            return 3;
        }
    }
    void I()
    {
        for(int i=1;i<=n;i++)
        {
            int t=0;
            for(int j=hd[i];j;j=nxt[j])++t;
            if(t>1)rt=i;
        }
        for(int i=1;i<=m;i++)
        {
            int x,y,ox,oy,r;
            scanf("%d %d %d %d %d",&x,&y,&ox,&oy,&r);
            st[++tp]=x;
            if(ox)
            {
                if(x!=y){st[++tp]=y;
                if(x!=rt && y!=rt)st[++tp]=rt;}
            }
            int ans=0;
            while(tp)
            {
                int t=st[tp--];
                if(f(t,y)<=r)++ans;
                if(oy)
                {
                    if(x!=y)
                    {
                        if(f(t,x)<=r)++ans;
                        if(x!=rt && y!=rt)
                        {
                            if(f(t,rt)<=r)++ans;
                        }
                    }
                }
            }
            printf("%d\n",ans);
        }
    }
}
namespace SOL2
{
    int fa[mn][20];
    int dep[mn];
    void dfs(int x,int y)
    {
        dep[x]=dep[y]+1;
        fa[x][0]=y;
        for(int i=1;i<20;i++)fa[x][i]=fa[fa[x][i-1]][i-1];
        for(int i=hd[x];i;i=nxt[i])
        {
            int u=to[i];
            if(u==y)continue;
            dfs(u,x);
        }
    }
    int lca(int x,int y)
    {
        if(dep[x]<dep[y])swap(x,y);
        for(int i=19;i>=0;i--)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
        if(x==y)return x;
        for(int i=19;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
        return fa[x][0];
    }
    int hyw[mn];
    bool cmp(int x,int y){return dep[x]>dep[y];}
    void I()
    {
        dfs(1,0);
        for(int i=1;i<=m;i++)
        {
            int x,y,ox,oy,r;
            scanf("%d %d %d %d %d",&x,&y,&ox,&oy,&r);
            int xl=x,xr=ox?y:x;
            int yl=y,yr=oy?x:y;
            int tx=lca(xl,xr);
            int ty=lca(yl,yr);
            hyw[1]=lca(xl,yl);
            hyw[2]=lca(xl,yr);
            hyw[3]=lca(xr,yl);
            hyw[4]=lca(xr,yr);
            sort(hyw+1,hyw+5,cmp);
            int t=lca(hyw[1],hyw[2]);
            int tf=lca(t,xl),tg=lca(t,xr);
            if(!((tf==tx && tg==t) || (tf==t && tg==tx)))
            {
                puts("0");
                continue;
            }
            tf=lca(t,yl),tg=lca(t,yr);
            if(!((tf==ty && tg==t) || (tf==t && tg==ty)))
            {
                puts("0");
                continue;
            }
            printf("%d\n",dep[hyw[1]]+dep[hyw[2]]-2*dep[t]+1);
        }
    }
}
namespace SOL56
{
    const int mn=2005;
    int rnk[mn],rnt;
    namespace Dtrie
    {
        map<int,int>a[mn];
        vector<int> v[mn];
        int ncnt=0;
        void clear()
        {
            while(ncnt)
            {
                v[ncnt].clear();
                a[ncnt--].clear();
            }
            v[0].clear();
            a[0].clear();
        }
        int st[mn],tp;
        void ins(int x)
        {
            // printf("insed%d\n",x);
            int t=0;
            for(int i=hd[x];i;i=nxt[i])
            {
                int u=to[i];
                if(!rnk[u])continue;
                st[++tp]=rnk[u];
            }
            sort(st+1,st+tp+1);
            while(tp)
            {
                int k=st[tp--];
                if(!a[t][k])a[t][k]=++ncnt;
                t=a[t][k];
            }
            v[t].push_back(x);
        }
        void dfs(int x)
        {
            rnt+=v[x].size();
            for(auto i:v[x])
            {
                rnk[i]=rnt;
            }
            for(auto [tt,t]:a[x])
            {
                dfs(t);
            }
        }
    }
    vector<int> v[mn];
    int ldp[mn];
    int f[mn][mn];
    void dfs(int x,int y)
    {
        
        ldp[x]=0;
        for(int i=hd[x];i;i=nxt[i])
        {
            int u=to[i];
            if(u==y)continue;
            dfs(u,x);
            ldp[x]=max(ldp[x],ldp[u]+1);
        }
    }
    void grnk(int rt)
    {
        for(int i=0;i<=n;i++)
        {
            rnk[i]=0;
            v[i].clear();
        }
        rnt=0;
        dfs(rt,0);
        for(int i=1;i<=n;i++)v[ldp[i]].push_back(i);
        for(int i=0;i<=n;i++)
        {
            Dtrie::clear();
            for(auto j:v[i])
            {
                Dtrie::ins(j);
            }
            Dtrie::dfs(0);
        }
        for(int i=1;i<=n;i++)
        {
            f[rt][i]=rnk[i];
            // printf("%d ",rnk[i]);
        }
        // puts("");
    }
    void I()
    {
        for(int i=1;i<=n;i++)
        {
            grnk(i);
        }
        for(int i=1;i<=m;i++)
        {
            int x,y,r;
            scanf("%d %d %*d %*d %d",&x,&y,&r);
            printf("%d\n",(n+1-f[x][y])<=r);
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&testc);
    scanf("%d",&n);
    for(int i=1;i<n;i++)
    {
        int x,y;
        scanf("%d %d",&x,&y);
        add(x,y);
        add(y,x);
    }
    scanf("%d",&m);
    if(testc==1)return SOL1::I(),0;
    if(testc==2)return SOL2::I(),0;
    SOL56::I();
}