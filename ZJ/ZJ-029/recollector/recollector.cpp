#include<bits/stdc++.h>
#define N 5050
using namespace std;
const int mod=998244353;
constexpr void add(int &x,int y){
    x+=y;if(x>=mod)x-=mod;    
}
constexpr void jian(int &x,int y){
    x-=y;if(x<0)x+=mod;
}
int npow(int x,int y){
    int ans=1;
    while(y){
        if(y&1)ans=1ll*ans*x%mod;
        y>>=1;x=1ll*x*x%mod;
    }
    return ans;
}
int inv[N];
vector<int>g[N];
vector<int>bian[N];
int zuichang[N];
int fa[N],siz[N];
int son[N];
void init(int u){
    zuichang[u]=1;
    siz[u]=1;
    son[u]=0;
    for(int v:bian[u]){
        if(v==fa[u])continue;
        g[u].push_back(v);
        fa[v]=u;init(v);
        siz[u]+=siz[v];
        zuichang[u]=max(zuichang[u],zuichang[v]+1);
        son[u]=1;
    }
    return;
}
int fuzhu[N];
void cheng(int *a,int *b,int &siz1,int siz2){
    for(int i=0;i<=siz1+siz2;i++)fuzhu[i]=0;
    for(int i=0;i<=siz1;i++){
        for(int j=0;j<=siz2;j++){
            fuzhu[i+j]=(1ll*a[i]*b[j]+fuzhu[i+j])%mod;
        }
    }
    siz1+=siz2;
    for(int i=0;i<=siz1;i++){
        a[i]=fuzhu[i];
    }
    return;
}
int linshia[N];
void chu(int *a,int *b,int siz1,int siz2){
    for(int i=0;i<=siz1-siz2;i++)fuzhu[i]=0;
    for(int i=0;i<=siz1;i++)linshia[i]=a[i];
    int sum=npow(b[siz2],mod-2);
    int now=siz1;
    for(int i=siz1-siz2;i>=0;i--){
        int jianqu=1ll*linshia[now]*sum%mod;
        for(int j=0;j<=siz2;j++){
            jian(linshia[now-siz2+j],1ll*jianqu*b[j]%mod);
        }
        add(fuzhu[i],jianqu);
        now--;
    }
    return;
}
int dp[N][N];
int a[N];
int meiyou[N];
void dfs(int u){
    meiyou[u]=0;
    if(son[u]==0){
        dp[u][1]=1;
        return;
    }
    for(int v:g[u]){
        dfs(v);
    }
    int daxiao=0;
    memset(a,0,sizeof(a));
    a[0]=1;
    for(int v:g[u]){
        if(v==son[u]){
            for(int i=1;i<=zuichang[v];i++){
                for(int qita=0;qita<=daxiao;qita++){
                    add(dp[u][i+1],
                    1ll*a[qita]*dp[v][i]%mod*inv[i+qita]%mod*i%mod);
                    add(meiyou[v],
                    1ll*a[qita]*dp[v][i]%mod*inv[i+qita]%mod*qita%mod);
                }
            }
        }
        cheng(a,dp[v],daxiao,zuichang[v]);
    }
    for(int v:g[u]){
        if(v==son[u])continue;
        chu(a,dp[v],daxiao,zuichang[v]);
        for(int i=1;i<=zuichang[v];i++){
            for(int qita=0;qita<=daxiao-zuichang[v];qita++){
                add(dp[u][i+1],
                1ll*fuzhu[qita]*dp[v][i]%mod*inv[i+qita]%mod*i%mod);
                add(meiyou[v],
                1ll*fuzhu[qita]*dp[v][i]%mod*inv[i+qita]%mod*qita%mod);
            }
        }
    }
    return;
}
void solve(){
    int n;scanf("%d",&n);
    for(int i=1;i<=n;i++){
        bian[i].clear();
        g[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;scanf("%d%d",&u,&v);
        bian[u].push_back(v);
        bian[v].push_back(u);
    }
    fa[1]=0;init(1);
    for(int i=1;i<=n;i++){
        sort(g[i].begin(),g[i].end(),[&](int x,int y){
            return zuichang[x]<zuichang[y];
        });
        if(son[i])son[i]=*g[i].rbegin();
        // printf("%d %d\n",i,son[i]);
        // for(int v:g[i])printf("    %d %d\n",i,v);
    }
    memset(dp,0,sizeof(dp));
    dfs(1);
    int ans=0;
    for(int i=1;i<=n;i++){
        // printf("%d %d %d\n",i,meiyou[i],siz[i]);
        add(ans,1ll*meiyou[i]*siz[i]%mod);
    }
    printf("%d\n",ans);
    return ;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++)inv[i]=npow(i,mod-2);
    int c,t;scanf("%d%d",&c,&t);
    while(t--){
        solve();
    }
    return 0;
}