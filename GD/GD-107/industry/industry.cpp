#include<bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define fr(i,a,b) for(int i=a;i<=b;++i)
#define fd(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
using ll=long long;
using ull=unsigned ll;
using ld=long double;
using pii=pair<int,int>;
template<typename T>
void chmax(T &x,T y){x=x>y?x:y;}
template<typename T>
void chmin(T &x,T y){x=x<y?x:y;}
constexpr int N=1e5;
int c,n,m;
vector<int>E[N+5];
namespace sub1
{
    constexpr int N=2000;
    struct A
    {
        int a[N+5];
        A()
        {
            memset(a,0,sizeof(a));
        }
    }val[N+5];
    bool operator>(A &x,A &y)
    {
        fd(i,n,0)
        {
            if(x.a[i]>y.a[i]) return 1;
            else if(x.a[i]<y.a[i]) return 0;
        }
        return 0;
    }
    bool operator==(A &x,A &y)
    {
        fr(i,0,n) if(x.a[i]!=y.a[i]) return 0;
        return 1;
    }
    void operator+=(A &x,A y)
    {
        fr(i,0,n) x.a[i]+=y.a[i];
    }
    void operator-=(A &x,A y)
    {
        fr(i,0,n) x.a[i]-=y.a[i];
    }
    A tr(A &x)
    {
        A res=x;
        fd(i,n,1) res.a[i]=res.a[i-1];
        res.a[0]=0;
        return res;
    }
    void dfs(int x,int f)
    {
        bool flg=0;
        for(int v:E[x])
        {
            if(v==f) continue;
            flg=1;
            dfs(v,x);
            val[x]+=tr(val[v]);
        }
        if(!flg) val[x].a[0]=1;
    }
    int tot;
    A num[3*N+5];
    int id[N+5][N+5];
    void dfs2(int x,int f)
    {
        for(int v:E[x])
        {
            if(v==f) continue;
            val[x]-=tr(val[v]);
            if(E[x].size()==1) val[x].a[0]=1;
            if(E[v].size()==1) val[v].a[0]=0;
            val[v]+=tr(val[x]);
            fr(i,1,n) id[v][i]=id[x][i];
            num[++tot]=val[x];
            id[v][x]=tot;
            num[++tot]=val[v];
            id[v][v]=tot;
            dfs2(v,x);
            val[v]-=tr(val[x]);
            if(E[v].size()==1) val[v].a[0]=1;
            if(E[x].size()==1) val[x].a[0]=0;
            val[x]+=tr(val[v]);
        }
    }
    int idx[3*N+5];
    int rk[3*N+5];
    int tmp[N+5];
    int ans[N+5][N+5];
    void solve()
    {
        dfs(1,0);
        fr(i,1,n) num[++tot]=val[i],id[1][i]=tot;
        dfs2(1,0);
        fr(i,1,tot) idx[i]=i;
        sort(idx+1,idx+1+tot,[](int x,int y){return num[x]>num[y];});
        int cur=0,cnt=0;
        fr(i,1,tot)
        {
            if(i>1&&num[idx[i]]==num[idx[i-1]]) ++cnt;
            else cur+=cnt+1,cnt=0;
            rk[idx[i]]=cur;
        }
        fr(x,1,n)
        {
            // if(x==1343)
            // {
            //     int sm=0;
            //     fr(i,1,n)
            //     {
            //         if(num[id[x][i]]>num[id[x][706]])
            //         {
            //             ++sm;
            //         }
            //     }
            //     printf("%d\n",sm);
            // }
            fr(i,1,n) tmp[i]=i;
            sort(tmp+1,tmp+1+n,[&](int a,int b){return rk[id[x][a]]<rk[id[x][b]];});
            cur=0,cnt=0;
            fr(i,1,n)
            {
                if(i>1&&rk[id[x][tmp[i]]]==rk[id[x][tmp[i-1]]]) ++cnt;
                else cur+=1+cnt,cnt=0;
                ans[x][tmp[i]]=cur;
            }
        }
        scanf("%d",&m);
        fr(_,1,m)
        {
            // if(_==314)
            // {
            //     printf("!");
            // }
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ans[s][t]<=r) puts("1");
            else puts("0");
        }
    }
}
namespace sub2
{
    int dep[N+5];
    int fa[N+5][20];
    void dfs(int x,int f)
    {
        fa[x][0]=f;
        dep[x]=dep[f]+1;
        for(int v:E[x])
        {
            if(v==f) continue;
            dfs(v,x);
        }
    }
    int getlca(int u,int v)
    {
        if(dep[u]<dep[v]) swap(u,v);
        fd(k,18,0) if(dep[fa[u][k]]>=dep[v]) u=fa[u][k];
        if(u==v) return u;
        fd(k,18,0) if(fa[u][k]!=fa[v][k]) u=fa[u][k],v=fa[v][k];
        return fa[u][0];
    }
    void solve()
    {
        dfs(1,0);
        fr(k,1,18) fr(i,1,n) fa[i][k]=fa[fa[i][k-1]][k-1];
        while(m--)
        {
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==0)
            {
                if(oy==0) printf("%d\n",s==t?1:0);
                else puts("1");
            }
            else
            {
                if(oy==0) puts("1");
                else printf("%d\n",dep[s]+dep[t]-2*dep[getlca(s,t)]+1);
            }
        }
    }
}
namespace sub3
{
    int rt;
    int c1,c2;
    int t1[5],t2[5];
    void solve()
    {
        fr(i,1,n) if(E[i].size()==n-1) rt=i;
        while(m--)
        {
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox)
            {
                if(s==rt)
                {
                    if(t==rt) t1[c1=1]=rt;
                    else c1=2,t1[1]=rt,t1[2]=t;
                }
                else
                {
                    if(t==rt) c1=2,t1[1]=rt,t1[2]=s;
                    else if(s==t) t1[c1=1]=s;
                    else c1=3,t1[1]=s,t1[2]=rt,t1[3]=t;
                }
            }
            else t1[c1=1]=s;
            if(oy)
            {
                if(s==rt)
                {
                    if(t==rt) t2[c2=1]=rt;
                    else c2=2,t2[1]=rt,t2[2]=t;
                }
                else
                {
                    if(t==rt) c2=2,t2[1]=rt,t2[2]=s;
                    else if(s==t) t2[c2=1]=s;
                    else c2=3,t2[1]=s,t2[2]=rt,t2[3]=t;
                }
            }
            else t2[c2=1]=t;
            int ans=0;
            fr(i,1,c1) fr(j,1,c2)
            {
                int x=t1[i],y=t2[j];
                if(x==rt)
                {
                    if(y==rt) ans+=(r>=1);
                    else ans+=(r>=2);
                }
                else
                {
                    if(y==rt) ans+=(r>=2);
                    else if(x==y) ans+=(r>=1);
                    else ans+=(r>=3);
                }
            }
            printf("%d\n",ans);
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    fr(i,2,n)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        E[u].pb(v);
        E[v].pb(u);
    }
    scanf("%d",&m);
    int rt=0;
    fr(i,1,n) if(E[i].size()==n-1) rt=i;
    if(rt) sub3::solve();
    else if(c==2) sub2::solve();
    else sub1::solve();
    return 0;
}