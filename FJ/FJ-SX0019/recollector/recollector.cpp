#include <bits/stdc++.h>
using namespace std;
const int N=5100,mod=998244353;
int n;
int inv[N];
vector <int> e[N];
int f[N][N];
int l[N][N],r[N][N];
int F[N];
int sl[N],sr[N];
int siz[N],d[N];
inline void add(int &x,int y){
    x=(x+y)%mod;
}
int ans;
void dfs(int x,int fa){
    siz[x]=0,d[x]=0;
    for(int y:e[x]){
        if(y==fa)
            continue;
        dfs(y,x);
        siz[x]+=siz[y];
        d[x]=max(d[x],d[y]);
    }
    siz[x]++;
    d[x]++;
    int p=0,q=0;
    sl[p]=sr[q]=0;
    if(e[x].size()==(fa!=0)){
        f[x][1]=1;
        return ;
    }
    l[0][0]=1;
    r[0][0]=1;
    for(int y:e[x]){
        if(y==fa)
            continue;
        sl[y]=sl[p]+d[p];
        for(int i=0;i<=sl[y];i++)
            F[i]=0;
        for(int i=0;i<=sl[p];i++)
            for(int j=0;j<=d[p];j++)
                add(F[i+j],1ll*l[p][i]*f[p][j]%mod);
        for(int i=0;i<=sl[y];i++)
            l[y][i]=F[i];
        p=y;
    }
    reverse(e[x].begin(),e[x].end());
    for(int y:e[x]){
        if(y==fa)
            continue;
        sr[y]=sr[q]+d[q];
        for(int i=0;i<=sr[y];i++)
            F[i]=0;
        for(int i=0;i<=sr[q];i++)
            for(int j=0;j<=d[q];j++)
                add(F[i+j],1ll*r[q][i]*f[q][j]%mod);
        for(int i=0;i<=sr[y];i++)
            r[y][i]=F[i];
        q=y;
    }
    for(int y:e[x]){
        for(int i=0;i<=sl[y]+sr[y];i++)
            F[i]=0;
        for(int i=0;i<=sl[y];i++)
            if(l[y][i])
                for(int j=0;j<=sr[y];j++)
                    add(F[i+j],1ll*l[y][i]*r[y][j]%mod);
        for(int k=0;k<=d[y];k++)
            for(int i=0;i<=sl[y]+sr[y];i++){
                int w=1ll*k*inv[k+i]%mod;
                int res=1ll*f[y][k]*F[i]%mod*w%mod;
                add(f[x][k+1],res);
                add(ans,1ll*res*(siz[x]-siz[y]-1)%mod);
            }
    }
}
void solve(){
    scanf("%d",&n);
    inv[1]=1;
    for(int i=2;i<=n;i++)
        inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    for(int i=1;i<=n;i++)
        e[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    memset(f,0,sizeof(f));
    f[0][0]=1;
    ans=0;
    dfs(1,0);
    printf("%d\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int cid,T;
    scanf("%d%d",&cid,&T);
    while(T--)
        solve();
    return 0;
}