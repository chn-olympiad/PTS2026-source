#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
    char c=getchar();
    int ans=0,f=1;
    while(c<48||c>57) (c==45?f=-1:1),c=getchar();
    while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();
    return ans*f;
}
const int N=1e5+10;
namespace xingzhi1{
    int n,m,root,d[N];
    inline int getrk(int x,int y){
        if (x==y) return 1;
        if (x==root) return 2;
        return (y==root?2:3);
    }
    inline vector<int> getrd(int x,int y){
        vector<int>tmp;
        tmp.push_back(x),tmp.push_back(y);
        if (x==y) tmp.pop_back();
        if (x==root||y==root);else tmp.push_back(root);
        return tmp;
    }
    void main(){
        n=read();
        for (int i=1;i<n;i++){
            int u=read(),v=read();
            d[u]++,d[v]++;
        }
        for (int i=1;i<=n;i++) if (d[i]==n-1){root=i;break;}
        m=read();
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            vector<int>tmp1,tmp2;
            if (ox==0) tmp1.push_back(s);else tmp1=getrd(s,t);
            if (oy==0) tmp2.push_back(t);else tmp2=getrd(s,t);
            int ans=0;
            for (auto i:tmp1) for (auto j:tmp2) if (getrk(i,j)<=r) ans++;
            printf("%lld\n",ans);
        }
    }
}
namespace xingzhi2{
    int n,m,dep[N],f[N][21];vector<int>g[N];
    void dfs(int u,int fa){
        dep[u]=dep[fa]+1;
        for (auto v:g[u]) if (v^fa) f[v][0]=u,dfs(v,u);
    }
    inline void init(){
        dfs(1,0);
        for (int j=1;j<=20;j++) for (int i=1;i<=n;i++) f[i][j]=f[f[i][j-1]][j-1];
    }
    inline int lca(int u,int v){
        if (dep[u]<dep[v]) swap(u,v);
        for (int i=20;i>=0;i--) if (dep[f[u][i]]>=dep[v]) u=f[u][i];
        if (u==v) return u;
        for (int i=20;i>=0;i--) if (f[u][i]^f[v][i]) u=f[u][i],v=f[v][i];
        return f[u][0];
    }
    inline int dis(int u,int v){int lc=lca(u,v);return dep[u]+dep[v]-dep[lc]-dep[f[lc][0]];}
    void main(){
        n=read();
        for (int i=1,u,v;i<n;i++) u=read(),v=read(),g[u].push_back(v),g[v].push_back(u);
        m=read();
        init();
        while(m--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if (ox==oy){
                if (ox==0) printf("%lld\n",s==t);
                else printf("%lld\n",dis(s,t));
            }
            else puts("1");
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c=read();
    if (c==1) xingzhi1::main();
    else if (c==2) xingzhi2::main();
    return 0;
}
