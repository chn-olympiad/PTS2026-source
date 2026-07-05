#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=1e5+5;
ll c,n,u,v,m,s,t,ox,oy,r,lb,a[2005][2005],sz[2005],fa[N],d[N],f[N][20],h[N],t1[10],t2[10];
vector<ll> G[N];
void dfs(int x,int fa,int s){
    lb=0;sz[x]=1;
    for(int y:G[x]){
        if(y!=fa) dfs(y,x,s),sz[x]+=sz[y],a[s][x]+=a[s][y]+1;
    }
}
void dfs2(int x){
    f[x][0]=fa[x];d[x]=d[fa[x]]+1;
    for(int i=1;i<20;i++) f[x][i]=f[f[x][i-1]][i-1];
    for(int y:G[x]){
        if(y!=fa[x]){
            fa[y]=x;dfs2(y);
        }
    }
}
int lca(int u,int v){
    if(d[u]>d[v]) swap(u,v);
    int D=d[v]-d[u];
    for(int i=0;i<20;i++){
        if(D&(1<<i)) v=f[v][i];
    }
    if(u==v) return u;
    for(int i=19;i>=0;i--){
        if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
    }
    return fa[u];
}
int dis(int u,int v){return d[u]+d[v]-2*d[lca(u,v)];}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;G[u].push_back(v);G[v].push_back(u);h[u]++;h[v]++;
    }
    if(5<=c&&c<=8){
        for(int i=1;i<=n;i++) dfs(i,0,i);
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;int ans=1;
            for(int i=1;i<=n;i++) ans+=(a[s][i]>a[s][t]);
            cout<<(ans<=r)<<"\n";
        }
    }else{
        dfs2(1);int p=-1;
        for(int i=1;i<=n;i++){
            if(h[i]==n-1) p=i;
        }
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(r==1){
                if(!ox&&!oy) cout<<(s==t)<<"\n";
                else if(ox&&oy) cout<<dis(s,t)+1<<"\n";
                else cout<<"1\n";
            }else if(r>=3){
                ll p1=ox?dis(s,t)+1:1,p2=oy?dis(s,t)+1:1;
                cout<<p1*p2<<"\n";
            }else{
                ll p1=ox?dis(s,t)+1:1,p2=oy?dis(s,t)+1:1;
                ll l1=0,l2=0,ans=p1*p2;
                if(ox){
                    if(s!=p) t1[l1++]=s;
                    if(t!=p&&t!=s) t1[l1++]=t;
                }else{
                    if(s!=p) t1[l1++]=s;
                }
                if(oy){
                    if(s!=p) t2[l2++]=s;
                    if(t!=p&&t!=s) t2[l2++]=t;
                }else{
                    if(t!=p) t2[l2++]=t;
                }
                for(int i=0;i<l1;i++){
                    for(int j=0;j<l2;j++){
                        if(t1[i]!=t2[j]) ans--;
                    }
                }
                cout<<ans<<"\n";
            }
        }
    }
    return 0;
}
