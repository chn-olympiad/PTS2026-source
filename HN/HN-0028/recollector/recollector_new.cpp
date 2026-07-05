#include<bits/stdc++.h>
#define reg register
#define ll long long
#define mp make_pair
#define pi pair<int,int>
#define db double
#define il inline
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
bool ST;
const ll mod=998244353,N=5005;
int n;
ll inv[N*2],dp[N],sum[N];
int nxt[N];
ll f[N][N],pre[N][N],suf[N][N];
vector<int>s[N],son[N],ton[N],st,rt;
ll pls(ll a,ll b){return (a+b)%mod;}
ll mns(ll a,ll b){return (a-b+mod)%mod;}
ll mul(ll a,ll b){return a*b%mod;}
ll qpow(ll a,ll b){
    ll res=1;while(b){
        if(b&1)res=mul(res,a);
        b>>=1,a=mul(a,a);
    }return res;
}
void clear(){
    for(reg int i=1;i<=n;i++){
        s[i].clear();
        son[i].clear();
        ton[i].clear();
        dp[i]=sum[i]=0;
        for(reg int j=1;j<=n;j++)
            f[i][j]=pre[i][j]=suf[i][j]=0;
    }
}
void dfs(int u,int fa){
    nxt[u]=fa;
    for(auto v:s[u]){
        if(v==fa)continue;
        dfs(v,u);
        son[u].push_back(v);
    }
    if(!son[u].size()){
        f[u][1]=1;
        ton[u].push_back(1);
        return;
    }
    for(reg int i=0;i<son[u].size();i++){
        int v=son[u][i];
        for(reg int j=1;j<=n;j++){
            pre[i][j]=0;
            if(i==0){
                pre[i][j]=f[v][j];
            }else{
                for(auto k:ton[v]){
                    if(k>j)break;
                    pre[i][j]=pls(pre[i][j],mul(pre[i-1][j-k],f[v][k]));
                }
            }
        }
    }
    for(reg int i=son[u].size()-1;i>=0;i--){
        int v=son[u][i];
        for(reg int j=1;j<=n;j++){
            suf[i][j]=0;
            if(i==son[u].size()-1){
                suf[i][j]=f[v][j];
            }else{
                for(auto k:ton[v]){
                    if(k>j)break;
                    suf[i][j]=pls(suf[i][j],mul(suf[i+1][j-k],f[v][k]));
                }
            }
        }
    }
    for(reg int i=0;i<son[u].size();i++){
        int v=son[u][i];
        for(reg int j=0;j<=n;j++)sum[j]=0;
        st.clear();
        sum[0]=(son[u].size()==1);
        if(sum[0])st.push_back(0);
        if(son[u].size()>1){
            if(i>0){
                rt.clear();
                for(reg int j=1;j<=n;j++)
                    if(pre[i-1][j])
                        rt.push_back(j);
            }
            for(reg int j=1;j<=n;j++){
                sum[j]=0;
                if(i==0){
                    sum[j]=suf[i+1][j];
                }else if(i==son[u].size()-1){
                    sum[j]=pre[i-1][j];
                }else{
                    for(auto k:rt){
                        if(k>j)break;
                        sum[j]=pls(sum[j],mul(pre[i-1][k],suf[i+1][j-k]));
                    }
                }
                if(sum[j])st.push_back(j);
            }
        }
        for(auto j:ton[v]){
            ll res=0;
            for(auto k:st)
                res=pls(res,mul(sum[k],inv[k+j]));
            res=mul(res,j);
            f[u][j+1]=pls(f[u][j+1],mul(f[v][j],res));
            dp[v]=pls(dp[v],mul(f[v][j],res));
        }
    }
    for(reg int i=1;i<=n;i++)
        if(f[u][i])
            ton[u].push_back(i);
}
void solve(){
    clear();
    n=read();
    for(reg int i=1;i<n;i++){
        int u=read(),v=read();
        s[u].push_back(v);
        s[v].push_back(u);
    }
    dfs(1,0);
    ll ans=0;
    for(reg int i=1;i<=n;i++){
        ll res=0;
        for(reg int u=i;u>1;u=nxt[u])
            res=pls(res,mns(1ll,dp[u]));
        ans=pls(ans,res);
    }
    printf("%lld\n",ans);
}
bool ED;
signed main(){
    //cerr<<(&ED-&ST)/1048576.0<<'\n';
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(reg int i=1;i<=10000;i++)
        inv[i]=qpow(i,mod-2);
    int opt=read(),T=read();
    while(T--){solve();}
    return 0;
}
