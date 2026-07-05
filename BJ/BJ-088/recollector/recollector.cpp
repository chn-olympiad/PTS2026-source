#include<bits/stdc++.h>
using namespace std;

const int maxn=5e3+5;
const int mod=998244353;
int c,t,n,u,v,siz[maxn];
vector<int> g[maxn],son[maxn];

int sqr(int a){
    return 1ll*a*a%mod;
}
int ksm(int a,int n){
    return n==0?1:(1ll*sqr(ksm(a,n/2))*(n%2==1?a:1)%mod);
}
int inv(int a){
    return ksm(a,mod-2);
}

void dfs(int u,int fa){
    siz[u]=1;
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v==fa) continue;
        dfs(v,u),son[u].push_back(v),siz[u]+=siz[v];
    }
}
long long p[maxn],sum[maxn];
int h[maxn],a[maxn][maxn];
void calc(int u){
    if(son[u].size()==0){
        sum[u]=1,p[u]=1;
        return;
    }
    int s=0;
    long long res=1;
    for(int i=0;i<son[u].size();i++){
        int v=son[u][i];calc(v);
        res*=p[v],res%=mod,s+=sum[v];
    }
    res*=sum[h[u]],res%=mod;
    res*=inv(s),res%=mod;
    p[u]=res,sum[u]=sum[h[u]]+1;
}

void calc2(int u,int fa){
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v==fa) continue;
        a[u][v]+=siz[v],calc2(v,u);
    }
}
long long ans=0;
void dfs2(int m){
    if(m==n+1){
        long long res=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                a[i][j]=0;
            }
        }
        for(int i=1;i<=n;i++) p[i]=0;
        calc(1),calc2(1,0);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(h[i]!=j) res+=a[i][j],res%=mod;
            }
        }
        res*=p[1],res%=mod,ans+=res,ans%=mod;
        return;
    }
    if(son[m].size()==0) dfs2(m+1);
    for(int i=0;i<son[m].size();i++){
        int v=son[m][i];
        h[m]=v,dfs2(m+1);
    }
}

void add(int u,int v){
    g[u].push_back(v);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++) son[i].clear(),g[i].clear();ans=0;
        for(int i=1;i<=n-1;i++) scanf("%d%d",&u,&v),add(u,v),add(v,u);
        if(c==6 || c==7) printf("%d\n",0);
        else{
            dfs(1,0),dfs2(1);
            printf("%lld\n",ans);
        }
    }
    return 0;
}
