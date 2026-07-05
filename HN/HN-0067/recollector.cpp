#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1510;
const int M=3010;
const int p=998244353;
int c,t,n,cnt;
int mi[N],mx[N],sz[N];
int head[N],nxt[M];
int to[M],pre[M],qp[N];
int ans[N],f[N][N];
int sl[M][N],sr[M][N];
void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=head[u];
    if(head[u])
    pre[head[u]]=cnt;
    head[u]=cnt;
}
int qpow(int x,int y){
    if(y==0)return 1;
    int s=qpow(x,y/2);
    if(y%2)return s*s%p*x%p;
    return s*s%p;
}
void dfs(int u,int fa){
    sz[u]=1;
    if(to[head[u]]==fa&&(!nxt[head[u]])){
        mi[u]=mx[u]=1;
        f[u][1]=1;
        return;
    }
    int sx=0,sy=0,vis=0;
    mi[u]=n+1;mx[u]=0;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];vis=e;
        if(v==fa){
            for(int i=sx;i<=sy;i++)
            sl[e][i]=sl[pre[e]][i];
            continue;
        }
        dfs(v,u);sz[u]+=sz[v];
        for(int i=sx;i<=sy;i++)
        for(int j=mi[v];j<=mx[v];j++)
        (sl[e][i+j]+=sl[pre[e]][i]*f[v][j]%p)%=p;
        sx+=mi[v];sy+=mx[v];
    }
    sx=0;sy=0;
    for(int e=vis;e;e=pre[e]){
        int v=to[e];
        if(v==fa){
            for(int i=sx;i<=sy;i++)
            sr[e][i]=sr[nxt[e]][i];
            continue;
        }
        for(int i=sx;i<=sy;i++)
        for(int j=mi[v];j<=mx[v];j++)
        (sr[e][i+j]+=sr[nxt[e]][i]*f[v][j]%p)%=p;
        sx+=mi[v];sy+=mx[v];
    }
    int vx=sx,vy=sy;
    sx=0;sy=0;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==fa)continue;
        mi[u]=min(mi[u],mi[v]+1);
        mx[u]=max(mx[u],mx[v]+1);
        for(int i=mi[u]-1;i<mx[u];i++)
        for(int x=sx;x<=sy;x++)
        for(int y=vx-sx-mi[v];y<=vy-sy-mx[v];y++){
            int sum=i*qp[x+y+i]%p*sl[pre[e]][x]%p
            *sr[nxt[e]][y]%p*f[v][i]%p;
            (f[u][i+1]+=sum)%=p;
            (ans[v]+=sum)%=p;
        }
        sx+=mi[v];sy+=mx[v];
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            add(u,v);add(v,u);
        }
        for(int i=1;i<=n;i++)
        qp[i]=qpow(i,p-2);
        sl[0][0]=sr[0][0]=1;
        dfs(1,0);int sum=0;ans[1]=1;
        for(int i=1;i<=n;i++)
        (sum+=(p+1-ans[i])%p*sz[i])%=p;
        cout<<sum<<endl;
        for(int i=0;i<=cnt;i++)
        nxt[i]=pre[i]=0;
        for(int i=0;i<=n;i++)
        head[i]=ans[i]=0;
        for(int i=0;i<=n;i++)
        for(int j=0;j<=n;j++)
        f[i][j]=0;
        for(int i=0;i<=2*n;i++)
        for(int j=0;j<=n;j++)
        sl[i][j]=sr[i][j]=0;cnt=0;
    }
    return 0;
}
