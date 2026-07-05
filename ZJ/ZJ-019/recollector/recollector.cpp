#include <bits/stdc++.h>
#define ll long long 
#define v1 first 
#define v2 second 
#define sc scanf 
#define pr printf 
#define INf 0x3f3f3f3f3f3f3f3fll
#define IINf 0x3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
bool bll1;
const int N=5e3+5;
const int mod=998244353;
void cadd(int &x,int y){
    if((x+=y)>=mod)x-=mod;
}
int add(int x,int y){  
    if((x+=y)>=mod)return x-mod;return x;
}
ll qpow(ll x,ll y=mod-2){
    ll ans=1;
    while(y){
        if(y&1)ans=ans*x%mod;
        x=x*x%mod;
        y>>=1;
    }return ans;
}
const int M=N<<1;
int tg[M];
int w[N];
int inv[N];

int init(int n){
    int lim=0;
    while((1<<lim)<=n)++lim;
    for(int i=0; i < 1<<lim; i++)tg[i]=(tg[i>>1]>>1)|((i&1)<<lim-1);
    return lim;
}
void NTT(int *a,int lim){
    for(int i=0; i < 1<<lim; i++){
        if(tg[i]<i)swap(a[i],a[tg[i]]);
    }
    for(int i=0; i < lim; i++){
        for(int j=0; j < 1<<lim; j+=1<<i+1){
            int wn=1;
            for(int l=0; l < 1<<i; l++){
                int x=a[l+j],y=(ll)a[l+j+(1<<i)]*wn%mod;
                a[l+j]=add(x,y);
                a[l+j+(1<<i)]=add(x,mod-y);
                wn=(ll)wn*w[i]%mod;
            }
        }
    }
}
void INTT(int *a,int lim){
    NTT(a,lim);
    reverse(a+1,a+(1<<lim));
    int inv=qpow(1<<lim);
    for(int i=0; i < 1<< lim; i++)a[i]=(ll)a[i]*inv%mod;
}
vector<int> v[N];
int p[N][N];
int len[N],sz[N];
int dp[M];
int pre[N][M],suf[N][M],mx1[N],mx2[N];
int ans;
void dfs(int k,int f){
    len[k]=1;sz[k]=1;
    for(auto y:v[k]){
        if(y==f)continue;
        dfs(y,k);
        len[k]=max(len[k],len[y]+1);
        sz[k]+=sz[y];
    }
    for(int i=0; i <= len[k]; i++)p[k][i]=0;
    if(sz[k]==1)p[k][1]=1;
    vector<int> g;
    for(auto y:v[k]){
        if(y==f)continue;
        g.push_back(y);        
    }
    for(int i=0; i <= g.size(); i++){
        for(int j=0; j <= sz[k]; j++)pre[i][j]=suf[i][j]=0;
    }
    pre[0][0]=1;mx1[0]=0;
    for(int i=1; i <= g.size(); i++){
        for(int l=0; l <= mx1[i-1]; l++)
        for(int j=1; j <= len[g[i-1]]; j++)
            cadd(pre[i][l+j],(ll)pre[i-1][l]*p[g[i-1]][j]%mod);
        mx1[i]=mx1[i-1]+len[g[i-1]];
    }
    suf[g.size()][0]=1;mx2[g.size()]=0;
    for(int i=(int)g.size()-1; i >= 0; i--){
        for(int l=0; l <= mx2[i+1]; l++)
        for(int j=1; j <= len[g[i]]; j++)
            cadd(suf[i][l+j],(ll)suf[i+1][l]*p[g[i]][j]%mod);
        mx2[i]=mx2[i+1]+len[g[i]];
    }
    for(int l=0; l < g.size(); l++){
        int y=g[l];
        // int mx=0;
        // for(int i=0; i <= sz[k]; i++)dp[i]=0;
        // dp[0]=1;
        // for(auto z:v[k]){
        //     if(z==y||z==f)continue;
        //     for(int i=0; i <= mx; i++)tmp[i]=dp[i],dp[i]=0;
        //     for(int i=0; i <= mx; i++){
        //         for(int j=1; j <= len[z]; j++){
        //             cadd(dp[i+j],(ll)tmp[i]*p[z][j]%mod);
        //         }
        //     }
        //     mx+=len[z];
        // }
        int lim=init(mx1[l]+mx2[l+1]);
        for(int i=mx1[l]+1; i < 1<<lim; i++)pre[l][i]=0;
        for(int i=mx2[l+1]+1; i < 1<<lim; i++)suf[l+1][i]=0;
        NTT(pre[l],lim);NTT(suf[l+1],lim);
        for(int i=0; i < 1<< lim; i++)dp[i]=(ll)pre[l][i]*suf[l+1][i]%mod;
        INTT(dp,lim);
        // for(int i=0; i <= mx1[l]+mx2[l]; i++)dp[i]=qpow(dp[i]);
        // for(int i=0; i <= mx1[l]+mx2[l]; i++)dp[i]=0;
        // for(int i=0; i <= mx1[l]; i++){
        //     for(int j=0; j <= mx2[l+1]; j++){
        //         cadd(dp[i+j],(ll)pre[l][i]*suf[l+1][j]%mod);
        //     }
        // }
        int sum=0;
        for(int i=1; i <= len[y]; i++){
            int sum2=0;
            for(int j=0; j <= mx1[l]+mx2[l+1]; j++){
                // cadd(p[k][i+1],(ll)inv[i+j]*(i)%mod*p[y][i]%mod*dp[j]%mod);
                cadd(sum2,(ll)inv[i+j]*dp[j]%mod);
            }
            sum2=(ll)sum2*i%mod*p[y][i]%mod;
            cadd(sum,sum2);
            cadd(p[k][i+1],sum2);
        }
        cadd(ans,(ll)add(1,mod-sum)*sz[y]%mod);
    }
}
bool bll2;
int a[N],b[N];
int main(){
    inv[0]=inv[1]=1;
    for(int i=2; i < N; i++)inv[i]=(ll)inv[mod%i]*(mod-mod/i)%mod;
    cerr<<(double)(&bll1-&bll2)/1024/1024<<'\n';
        for(int i=0; i < 15; i++)w[i]=qpow(3,mod-1>>i+1);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int _,t;
    sc("%d%d",&_,&t);
    while(t--){
        int n;
        sc("%d",&n);
        for(int i=1; i <= n; i++)v[i].clear();
        for(int i=1,x,y; i < n; i++){
            sc("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        ans=0;
        dfs(1,0);
        pr("%d\n",ans);
    }
    return 0;
}