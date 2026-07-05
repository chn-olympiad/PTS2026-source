#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const long long mod=998244353;
long long inv_num[5010];
long long inv(long long num){
    long long pre=mod-2,ans=1;
    while(pre){
        if(pre&1){
            ans=ans*num%mod;
        }
        num=num*num%mod;
        pre>>=1;
    }
    return ans;
}
vector<int> G[5010],T[5010];
long long dp[5010][5010],sum[5010][5010],max_dep[5010],child[5010],ans,ans2;
void dfs(int u,int fa,long long dep){
    max_dep[u]=1;
    child[u]=1;
    ans2+=dep;
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v!=fa){
            dfs(v,u,dep+1);
            T[u].push_back(v);
            max_dep[u]=max(max_dep[u],max_dep[v]+1);
            child[u]+=child[v];
        }
    }
}
long long tmp[5010],tmp2[5010];
void calc(int u){
    if(T[u].empty()){
        dp[u][1]=1;
        return ;
    }
    int pre_sum=0;
    sum[u][0]=1;
    for(int i=0;i<T[u].size();i++){
        int v=T[u][i];
        calc(v);
        for(int cnt_u=0;cnt_u<=pre_sum+max_dep[v];cnt_u++){
            tmp[cnt_u]=0;
        }
        for(int cnt_u=0;cnt_u<=pre_sum;cnt_u++){
            for(int cnt_v=0;cnt_v<=max_dep[v];cnt_v++){
                tmp[cnt_u+cnt_v]+=sum[u][cnt_u]*dp[v][cnt_v]%mod;
                tmp[cnt_u+cnt_v]%=mod;
            }
        }
        for(int cnt_u=0;cnt_u<=pre_sum+max_dep[v];cnt_u++){
            sum[u][cnt_u]=tmp[cnt_u];
        }
        pre_sum+=max_dep[v];
    }
    for(int i=0;i<T[u].size();i++){
        int v=T[u][i];
        long long num=inv(dp[v][max_dep[v]]);
        for(int j=0;j<=pre_sum;j++){
            tmp[j]=sum[u][j];
        }
        long long pre;
        for(int j=pre_sum-max_dep[v];j>=0;j--){
            pre=tmp[j+max_dep[v]]*num%mod;
            tmp2[j]=pre;
            for(int k=0;k<=max_dep[v];k++){
                tmp[j+k]+=mod-pre*dp[v][k]%mod;
                tmp[j+k]%=mod;
            }
        }
        long long pre_num;
        for(int cnt_u=0;cnt_u<=pre_sum-max_dep[v];cnt_u++){
            for(int cnt_v=0;cnt_v<=max_dep[v];cnt_v++){
                pre_num=dp[v][cnt_v]*tmp2[cnt_u]%mod*cnt_v%mod*inv_num[cnt_u+cnt_v]%mod;
                dp[u][cnt_v+1]+=pre_num;
                dp[u][cnt_v+1]%=mod;
                ans+=child[v]*pre_num%mod;
                ans%=mod;
            }
        }
    }
}
void solve(){
    int n;
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        G[i].clear();
        T[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans2=0;
    dfs(1,-1,0);
    for(int i=1;i<=n;i++){
        for(int j=0;j<=max_dep[i];j++){
            dp[i][j]=0;
        }
        for(int j=0;j<=child[i];j++){
            sum[i][j]=0;
        }
    }
    inv_num[0]=1;
    for(int i=1;i<=n;i++){
        inv_num[i]=inv_num[i-1]*i%mod;
    }
    long long tmp=inv(inv_num[n]);
    for(int i=n;i>=1;i--){
        inv_num[i]=inv_num[i-1]*tmp%mod;
        tmp=tmp*i%mod;
    }
    ans=0;
    calc(1);
    printf("%lld\n",((ans2-ans)%mod+mod)%mod);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    while(T--){
        solve();
    }
    return 0;
}