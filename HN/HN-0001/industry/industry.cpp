#include<bits/stdc++.h>
#define int long long
using namespace std;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
char buf[1<<23],*p1=buf,*p2=buf;
int read(){int p=0,flg=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-') flg=-1;c=getchar();}while(c>='0'&&c<='9'){p=p*10+c-'0';c=getchar();}return p*flg;}
int c,n,m,f[100010],dep[100010],dfn[100010],ed[100010],id[100010],tim,st[100010][21],vis[100010],g[2010][2010];vector<int>e[100010],s[100010];
vector<int>get(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);vector<int>V;for(;dep[u]>dep[v];u=f[u]) V.push_back(u);
    for(;u^v;u=f[u],v=f[v]) V.push_back(u),V.push_back(v);V.push_back(u);return V;
}
int lca(int u,int v){
    if(u==v) return u;u=dfn[u];v=dfn[v];if(u>v) swap(u,v);
    int k=__lg(v-u++);return dfn[st[u][k]]<dfn[st[v-(1<<k)+1][k]]?st[u][k]:st[v-(1<<k)+1][k];
}
int in(int u,int v){return dfn[u]<=dfn[v]&&dfn[v]<=ed[u];}
void subA(){
    int p=0;for(int i=1;i<=n;i++) if(e[i].size()==n-1){p=i;break;}
    while(m--){
        int u=read(),v=read(),ox=read(),oy=read(),r=read(),ans=0;vector<int>Vx,Vy;
        if(!ox) Vx.push_back(u);else Vx=get(u,v);if(!oy) Vy.push_back(v);else Vy=get(u,v);
        for(int x:Vx) for(auto y:Vy){
            if(x==p){
                int v=(x==y?1:2);
                ans+=(v<=r);
            }else{
                int v=(x==y?1:y==p?2:3);
                ans+=(v<=r);
            }
        }cout<<ans<<'\n';
    }
}
void sub2(){
    while(m--){
        int u=read(),v=read(),ox=read(),oy=read(),r=read(),ans=0;vector<int>Vx,Vy;
        if(!ox) Vx.push_back(u);else Vx=get(u,v);if(!oy) Vy.push_back(v);else Vy=get(u,v);
        for(auto i:Vx) vis[i]=1;for(auto i:Vy) ans+=vis[i];for(auto i:Vx) vis[i]=0;
        cout<<ans<<'\n';
    }
}
void sub3(){
    while(m--){
        int u=read(),v=read(),ox=read(),oy=read(),r=read();
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) g[i][j]=-1;
        function<int(int,int)>cmp=[&](int x,int y)->int{
            if(~g[x][y]) return g[x][y];
            for(int i=0;i<min(s[x].size(),s[y].size());i++){
                int o=cmp(s[x][i],s[y][i]);
                if(o^2){
                    g[x][y]=o;
                    g[y][x]=o^1;
                    return o;
                }
            }
            if(s[x].size()>s[y].size()){
                g[x][y]=1;
                g[y][x]=0;
                return 1;
            }
            if(s[x].size()<s[y].size()){
                g[x][y]=0;
                g[y][x]=1;
                return 0;
            }
            g[x][y]=g[y][x]=2;
            return 2;
        };
        function<void(int,int)>dfs=[&](int u,int fa){
            s[u].clear();
            id[dfn[u]=++tim]=u;
            for(auto v:e[u]) if(v^fa) dfs(v,u);ed[u]=tim;
            for(int i=dfn[u]+1;i<=ed[u];i++) s[u].push_back(id[i]);
            sort(s[u].begin(),s[u].end(),[&](int i,int j){return cmp(i,j)==1;});
        };tim=0;dfs(u,0);
        int res=1;for(int i=1;i<=n;i++) res+=!cmp(v,i);cout<<(res<=r)<<'\n';
    }
}
signed main(){
    freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
    c=read();n=read();for(int i=1;i<n;i++){int u=read(),v=read();e[u].push_back(v);e[v].push_back(u);}m=read();
    function<void(int,int)>dfs=[&](int u,int fa){
        f[u]=st[dfn[u]=++tim][0]=fa;dep[u]=dep[fa]+1;
        for(auto v:e[u]) if(v^fa) dfs(v,u);ed[u]=tim;
    };dfs(1,0);for(int j=1;j<=20;j++) for(int i=1;i+(1<<j)-1<=n;i++) st[i][j]=dfn[st[i][j-1]]<dfn[st[i+(1<<j-1)][j-1]]?st[i][j-1]:st[i+(1<<j-1)][j-1];
    if(c==1){subA();return 0;}
    if(c==2){sub2();return 0;}
    if(5<=c&&c<=6){sub3();return 0;}
    return 0;
}