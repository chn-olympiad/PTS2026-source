#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;

namespace Rewrite{
    int n;
    vector<int>ed[5005],son[5005];
    ll inv[100005];
    struct Poly{
        vector<ll>a;
        friend Poly operator *(Poly x,Poly y){
            Poly res;res.a.clear();
            for(int i=0;i<x.a.size();i++){
                for(int j=0;j<y.a.size();j++){
                    if(res.a.size()<=i+j)res.a.push_back(0);
                    res.a[i+j]+=x.a[i]*y.a[j];
                    res.a[i+j]%=mod;
                }
            }
            return res;
        }
    }dp[5005],pre[5005],suf[5005];
    int len[5005],sz[5005];ll ans=0;
    void dfs(int x,int fa){
        len[x]=1;
        int mx=0;sz[x]=1;
        for(auto v:ed[x]){
            if(v==fa)continue;
            dfs(v,x);
            sz[x]+=sz[v];
            son[x].push_back(v);
            mx+=len[v]+1;
            len[x]=max(len[x],len[v]+1);
        }
        if(son[x].size()==0){
            dp[x].a.push_back(0);
            dp[x].a.push_back(1);
            return;
        }
        for(int i=0;i<son[x].size();i++){
            pre[i].a.clear();
            suf[i].a.clear();
        }
        for(int i=0;i<son[x].size();i++){
            if(i)
            pre[i]=pre[i-1]*dp[son[x][i]];
            else
            pre[i]=dp[son[x][i]];
        }
        for(int i=son[x].size()-1;i>=0;i--){
            if(i+1!=son[x].size())
            suf[i]=suf[i+1]*dp[son[x][i]];
            else
            suf[i]=dp[son[x][i]];
        }
        for(int i=0;i<son[x].size();i++){
            Poly c;c.a.clear();
            c.a.push_back(1);
            if(i!=0)c=c*pre[i-1];
            if(i+1!=son[x].size())c=c*suf[i+1];
            int v=son[x][i];
            ll cc=1;
            for(int j=0;j<dp[x].a.size();j++){
                cc+=dp[x].a[j];
            }
            for(int j=0;j<c.a.size();j++){
                for(int k=0;k<dp[v].a.size();k++){
                    while(dp[x].a.size()<=k+1)dp[x].a.push_back(0);
                    // cout<<dp[x].a.size()<<" "<<k+1<<endl;
                    // cout<<c.a.size()<<" "<<j<<endl;
                    // cout<<dp[v].a.size()<<" "<<k<<endl;
                    dp[x].a[k+1]+=c.a[j]*dp[v].a[k]%mod*inv[j+k]%mod*k;
                    dp[x].a[k+1]%=mod;
                }
            }
            for(int j=0;j<dp[x].a.size();j++){
                cc-=dp[x].a[j];
            }
            cc=(cc%mod+mod)%mod;
            ans+=sz[v]*cc;ans%=mod;
        }
    }
    ll qpow(ll x,ll y){
        if(y==0)return 1;
        ll z=qpow(x,y/2);
        z=z*z%mod;
        if(y&1)z=z*x%mod;
        return z;
    }
    ll Inv(ll x){
        return qpow(x%mod,mod-2);
    }
    void init(){
        for(int i=1;i<=1e5;i++){
            inv[i]=Inv(i);
        }
    }
    void Nakatsu_Shizuru(){
        cin>>n;ans=0;
        for(int i=1;i<=n;i++){
            ed[i].clear();
            son[i].clear();
            dp[i].a.clear();len[i]=0;sz[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ed[u].push_back(v);
            ed[v].push_back(u);
        }   
        for(int i=1;i<=n;i++)random_shuffle(ed[i].begin(),ed[i].end());
        dfs(1,1);     
        cout<<ans<<endl;
        return;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T=1,C;
    cin>>C>>T;
    Rewrite::init();
    while(T--){
        Rewrite::Nakatsu_Shizuru();
    }
    return 0;
}