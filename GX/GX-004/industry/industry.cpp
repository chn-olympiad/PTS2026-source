#include<bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f;
const int N=5110;

inline int read()
{
    int f=1,x=0; char ch=getchar();
    while(!isdigit(ch)) { if(ch=='-') f=-1;  ch=getchar(); }
    while(isdigit(ch))  { x=x*10+ch-'0';     ch=getchar(); }
    return f*x;
}

vector<int> e[N];
int n;

int siz[N],dfn[N],idx;
int pos[N];
void dfs(int u,int fa)
{
    siz[u]=1,dfn[u]=++idx;
    for(auto v:e[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
}

vector<string> tmp;
string w[N];
int f[N][N];

bool rule(string u,string v)
{
    int zu=0,lenu=u.size();
    int zv=0,lenv=v.size();
    for(int i=0;i<min(lenu,lenv);i++)
    {
        zu+=( u[i]=='(' ? +1:-1 );
        zv+=( v[i]=='(' ? +1:-1 );
        if(zu>zv) return true;
        if(zu<zv) return false;
    }
}

void calc(int u,int fa)
{
    for(auto v:e[u])
    {
        if(v==fa) continue;
        calc(v,u);
    }
    tmp.clear();
    for(int i=dfn[u]+1;i<dfn[u]+siz[u];i++)
      tmp.push_back(w[pos[i]]);
    sort(tmp.begin(),tmp.end(),rule);
    w[u]="(";
    for(auto s:tmp) w[u]+=s;
    w[u]+=")";
}

bool check(string u,string v)
{
    int lenu=u.size(),lenv=v.size();
    if(lenu!=lenv) return false;
    for(int i=0;i<lenu;i++)
      if(u[i]!=v[i])
        return false;
    return true;
}

signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int qN=read(); n=read();
    for(int i=1;i<n;i++)
    {
        int u=read(),v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int rt=10;rt<=n;rt++)
    {
        for(int i=1;i<=n;i++)
          siz[i]=dfn[i]=0;
        idx=0; dfs(rt,0);
        for(int i=1;i<=n;i++)
          pos[dfn[i]]=i;
        calc(rt,0);
        sort(w+1,w+n+1,rule);
        int rk=0;
        for(int i=1;i<=n;i++)
        {
            rk+=!check(w[i],w[i-1]);
            f[rt][i]=rk;
        }
    }
    int qQ=read();
    while(qQ--)
    {
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        int ans=0;
        if(!ox && !oy)
        {
             if(f[s][t]<=r) ans++;
             printf("%d\n",ans);
             continue;
        }
    }
    return 0;
}
