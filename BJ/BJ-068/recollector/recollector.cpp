#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=5000+5,mod=998244353;
int c,T,n,tot,to[N<<1],nxt[N<<1],head[N],d[N],sz[N];
int f[N][N],g[N][N],h[N][N],son[N],res[N],deg[N],inv[N],up[N];
void add(int u,int v){
    to[++tot]=v; nxt[tot]=head[u]; head[u]=tot;
}
void dfs0(int u,int fa){
    sz[u]=1; d[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs0(v,u); sz[u]+=sz[v];
        d[u]=max(d[u],d[v]+1);
    }
}
int qpow(int a,int b){
    if(b==0) return 1;
    int res=qpow(a,b/2); res=res*res%mod;
    if(b%2==1) res=res*a%mod;
    return res;
}
void dfs(int u,int fa){
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs(v,u);
    }
    int cnt=0;
    for(int i=1;i<=cnt+1;i++) up[i]=0;
    for(int i=head[u];i;i=nxt[i]){
        if(to[i]==fa) continue;
        son[++cnt]=to[i]; up[cnt]=up[cnt-1]+d[to[i]];
    }
    if(cnt==0){
        f[u][1]=1; return;
    }
    for(int i=1;i<=cnt+1;i++){
        for(int j=0;j<=n;j++) g[i][j]=h[i][j]=0;
    }
    g[0][0]=1;
    for(int i=1;i<=cnt;i++){
        for(int j=1;j<=up[i];j++){
            for(int k=1;k<=j;k++){
                g[i][j]=(g[i][j]+g[i-1][j-k]*f[son[i]][k]%mod)%mod;
            }
        }
    }
    h[cnt+1][0]=1;
    for(int i=cnt;i>=1;i--){
        for(int j=1;j<=up[cnt]-up[i-1];j++){
            for(int k=1;k<=j;k++){
                h[i][j]=(h[i][j]+h[i+1][j-k]*f[son[i]][k]%mod)%mod;
                //  if(u==1&&i==2&&j==2) cout<<k<<" "<<son[i]<<" "<<f[son[i]][k]<<"??\n";
            }
        }
    }
    for(int i=1;i<=cnt;i++){
        int v=son[i]; int sum=0;
       // if(u==1) cout<<"?"<<v<<"\n";
        for(int z=1;z<=d[v];z++){
            if(f[v][z]==0) continue;
            int hv=0;
            for(int x=0;x<=up[i-1];x++){
                if(g[i-1][x]==0) continue;
                for(int y=0;y<=up[cnt]-up[i];y++){
                    hv=(hv+g[i-1][x]*h[i+1][y]%mod*f[v][z]%mod*z%mod*inv[x+y+z]%mod)%mod;
                }
            }    
            sum=(sum+hv)%mod; f[u][z+1]=(f[u][z+1]+hv)%mod;
            //if(v==2) cout<<hv<<" ? "<<1*qpow(4,mod-2)%mod<<"\n";
        }                    
        res[v]=(1-sum+mod)%mod;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>c>>T;
    while(T--){
        cin>>n; tot=0;
        for(int i=1;i<=n;i++) head[i]=0,sz[i]=0,d[i]=0;
        memset(f,0,sizeof(f)); memset(g,0,sizeof(g)); memset(h,0,sizeof(h));
        memset(son,0,sizeof(son)); memset(res,0,sizeof(res)); memset(deg,0,sizeof(deg));
        memset(up,0,sizeof(up));
        bool flag=1;
        for(int i=1;i<n;i++){
            int u,v; cin>>u>>v; add(u,v); add(v,u); deg[u]++; deg[v]++;
            if(deg[u]>2||deg[v]>2) flag=0;
        }
        if(flag) { cout<<"0\n"; continue; }
        for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
        dfs0(1,0);
        dfs(1,0);
        int ans=0;
        for(int i=1;i<=n;i++){
            ans=(ans+res[i]*sz[i]%mod)%mod;
        }
        cout<<ans<<"\n";
    }
    //cerr<<clock()*1.0/CLOCKS_PER_SEC;
    return 0;
}