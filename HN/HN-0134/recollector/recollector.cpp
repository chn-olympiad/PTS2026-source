/*
只花了 114514 min 也没有打完。

最好有暴力对拍。

SSH5307
*/
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5000,P=998244353;
int n,m;
int dp[N+5][N+5],mdep[N+5],suf[N+5],g[N+5],pre[N+5][N+5],pres[N+5];
vector<int> gph[N+5];
int inv[N+5],sz[N+5],fa[N+5];
ll ans;
void dfs(int u){
    sz[u]=1;
    mdep[u]=1;
    int cnt=0;
    for(int v:gph[u]){
        if(v==fa[u]) continue;
        fa[v]=u;
        dfs(v);
        sz[u]+=sz[v];
        ++cnt;
        mdep[u]=max(mdep[u],mdep[v]+1);
    }
    for(int i=1;i<=mdep[u];++i) dp[u][i]=0;
    if(cnt==0){
        dp[u][0]=0;
        dp[u][1]=1;
        return;
    }
    cnt=0;
    int num=0;
    pre[0][0]=1;
    pres[0]=0;
    for(int v:gph[u]){
        if(v==fa[u]) continue;
        num+=mdep[v];
        pres[++cnt]=num;
        for(int i=num;i>=1;--i){
            pre[cnt][i]=0;
            for(int j=max(1,i-num+mdep[v]);j<=min(i,mdep[v]);++j){
                pre[cnt][i]=(pre[cnt][i]+(ll)pre[cnt-1][i-j]*dp[v][j])%P;
            }
        }
        //cout<<v<<"\n";
        //for(int i=0;i<=num;++i) cout<<pre[cnt][i]<<" \n"[i==num];
    }
    num=0;
    suf[0]=1;
    for(int idd=gph[u].size()-1;idd>=0;--idd){
        int v=gph[u][idd];
        if(v==fa[u]) continue;
        for(int i=pres[cnt-1];i>=0;--i){
            for(int j=num;j>=0;--j){
                g[i+j]=(g[i+j]+(ll)pre[cnt-1][i]*suf[j])%P;
            }
        }
        //cout<<v<<"\n";
        for(int i=0;i<=pres[cnt-1]+num;++i){
            //cout<<g[i]<<" \n"[i==pres[cnt-1]+num];
            for(int j=1;j<=mdep[v];++j){
                dp[u][j+1]=(dp[u][j+1]+(ll)g[i]*dp[v][j]%P*j%P*inv[i+j])%P;
                ans=(ans+(ll)g[i]*dp[v][j]%P*j%P*inv[i+j]%P*(sz[u]-sz[v]-1ll))%P;
            }
            g[i]=0;
        }
        num+=mdep[v];
        for(int i=num;i>=1;--i){
            suf[i]=0;
            for(int j=max(1,i-num+mdep[v]);j<=min(i,mdep[v]);++j){
                suf[i]=(suf[i]+(ll)suf[i-j]*dp[v][j])%P;
                //cout<<suf[i-j]<<" "<<dp[v][j]<<"\n";
            }
        }
        suf[0]=0;
        //for(int i=0;i<=num;++i) cout<<suf[i]<<" \n"[i==num];
        --cnt;
    }
}
void solve(){

    for(int i=1;i<=n;++i) gph[i].clear();
    cin>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        gph[u].emplace_back(v);
        gph[v].emplace_back(u);
    }
    //cout<<"fuck\n";
    ans=0;
    dfs(1);
    cout<<ans<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    inv[1]=1;
    for(int i=2;i<=N;++i){
        inv[i]=(ll)(P-P/i)*inv[P%i]%P;
    }
    int type,Tcases=1;
    cin>>type>>Tcases;
    while(Tcases--) solve();
    return 0;
}
/*
48+30+12
如果你看到了这里，我就告诉你一个“惊喜”吧。

AI 说要用清晰的变量名。

可惜我没听。

AFO

不会 T1

复杂度 O(n^3)

T2 全 1 没打出来。
*/