#include<bits/stdc++.h>
using namespace std;
const int N=5050,M=998244353;
#define int long long
int n,c,T,f[N],dp[N][N],g[N][N],fa[N],res[N],siz[N],pre[N][N],nxt[N][N];
vector<int>e[N];
vector<int>dp_[N],pre_[N],nxt_[N];
int ksm(int a,int k){
    if(!k)return 1;
    if(k&1)return a*ksm(a*a%M,k/2)%M;
    return ksm(a*a%M,k/2);
}
void dfs(int u){
    dp[u][1]=1;
    siz[u]=1;
    int num=0;
    for(int v:e[u]){
        if(v==fa[u])continue;
        fa[v]=u;
        dfs(v);
        dp[u][1]=0;
        siz[u]+=siz[v];
        num++;
    }
    if(num==1){
        for(int v:e[u]){
            if(v==fa[u])continue;
            f[v]=1;
            for(int i:dp_[v]){
                dp[u][i+1]=dp[v][i];
                dp_[u].push_back(i+1);
            }
        }      
        return ;
    }
    pre[0][0]=1;
    pre_[0].push_back(0);    
    nxt[num+1][0]=1;
    nxt_[num+1].push_back(0);       
    int now=1;
    for(int v:e[u]){
        if(v==fa[u])continue;
        for(int i:pre_[now-1]){
            for(int j:dp_[v]){
                (res[i+j]+=pre[now-1][i]*dp[v][j]%M)%=M;
            }
        }
        for(int i=0;i<=siz[u];i++){
            if(res[i])pre[now][i]=res[i],pre_[now].push_back(i);
            res[i]=0;
        }        
        now++;
    }  
    now=num;
    for(int kk=e[u].size()-1;kk>=0;kk--){
        int v=e[u][kk];
        if(v==fa[u])continue;
        for(int i:nxt_[now+1]){
            for(int j:dp_[v]){
                (res[i+j]+=nxt[now+1][i]*dp[v][j]%M)%=M;
            }
        }
        for(int i=0;i<=siz[u];i++){
            if(res[i])nxt[now][i]=res[i],nxt_[now].push_back(i);
            res[i]=0;
        }          
        now--;
    }
    now=1;
    for(int v:e[u]){
        if(v==fa[u])continue;     
        for(int i=0;i<=n;i++)res[i]=0;
        if(now==1){
            for(int i=0;i<=n;i++)res[i]=nxt[2][i];
        }else if(now==num){
            for(int i=0;i<=n;i++)res[i]=pre[num-1][i];
        }else{
            for(int j:nxt_[now+1]){
                for(int i:pre_[now-1]){
                    (res[i+j]+=pre[now-1][i]*nxt[now+1][j]%M)%=M;
                }       
            }            
        }
        if(num==1)res[0]=1;
        vector<int>wz;
        for(int i=0;i<=siz[u];i++)if(res[i])wz.push_back(i);
        for(int j:dp_[v]){
            for(int i:wz){
                (f[v]+=dp[v][j]*res[i]%M*j%M*ksm(i+j,M-2)%M)%=M;
                (dp[u][j+1]+=dp[v][j]*res[i]%M*j%M*ksm(i+j,M-2)%M)%=M;  
            }
        }
        now++;
        for(int i=0;i<=n;i++)res[i]=0;
    }     
    for(int i=0;i<=n;i++)if(dp[u][i])dp_[u].push_back(i);
    for(int i=0;i<=num+1;i++){
        for(int j:pre_[i])pre[i][j]=0;
        for(int j:nxt_[i])nxt[i][j]=0;
        pre_[i].clear();
        nxt_[i].clear();
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    dfs(1);
    int ans=0;
    for(int i=1;i<=n;i++){
        if(f[i])(ans+=(1-f[i]+M)%M*siz[i]%M)%=M;
    }
    cout<<ans<<'\n';
    for(int i=0;i<=n+1;i++){
        e[i].clear();
        f[i]=0,res[i]=0,fa[i]=0,siz[i]=0;
        dp_[i].clear();
        for(int j=0;j<=n+1;j++){
            dp[i][j]=0;
        }
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--)solve();
    return 0;
}