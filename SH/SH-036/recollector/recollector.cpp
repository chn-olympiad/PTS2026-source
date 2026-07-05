#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
int c,t;
int n;
vector<int>G[N];
int siz[N],sizz[N];
long long dp[N][N];
long long flag2[N][N];
int flag3[N][N],flag4[N][N];
long long ans,mod=998244353;
void dfs(int now,int fa){
    siz[now]=1;
    sizz[now]=1;
    for(int x:G[now]){
        if(x==fa)   continue;
        dfs(x,now);
        siz[now]=max(siz[now],siz[x]+1);
        sizz[now]+=sizz[x];
    }
}
int b[N],cnt,sum1[N];
long long inv[N];
long long quick_pow(long long a,long long b){
    long long cnt=1;
    while(b){
        if(b&1){
            cnt*=a;
            cnt%=mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return cnt;
}
void dfs2(int now,int fa){
    for(int x:G[now]){
        if(x==fa)   continue;
        dfs2(x,now);
        ans+=sizz[x];
        ans%=mod;
    }
    cnt=0;
    for(int x:G[now]){
        if(x==fa)   continue;
        b[++cnt]=x;
    }
    if(cnt==1){
        int son=b[1];
        for(int i=1;i<=siz[now];i++){
            dp[now][i]=dp[son][i-1];
        }
        ans-=sizz[son];
        ans%=mod;
        return;
    }
    for(int i=1;i<=cnt;i++){
        sum1[i]=sum1[i-1]+siz[b[i]];
    }
    if(sizz[now]==1){
        dp[now][1]=1;
        return;
    }
    /*for(int i=1;i<=cnt;i++){
        for(int j=0;j<=sum2[i+1];j++){
            for(int z=0;z<=min(j,siz[b[i]]);z++){
                flag[i][j]+=flag[i-1][j+z]*dp[b[i]][z]%mod;
                flag[i][j]%=mod;
            }
        }
    }*/
    for(int j=1;j<=sizz[now];j++){
        flag2[cnt+1][j]=inv[j];
    }
    for(int i=1;i<=cnt;i++){
        for(int j=0;j<=sum1[i];j++){
            flag2[i][j]=0;
            //tott++;
        }
    }
    for(int i=1;i<=cnt;i++){
        for(int j=0;j<=sum1[i];j++){
            flag3[i][j]=0;
            //tott++;
        }
        for(int j=0;j<=sizz[b[i]];j++){
            flag4[i][j]=0;
            //tott++;
        }
    }
    for(int i=cnt;i>=1;i--){
        for(int j=0;j<=sum1[i-1];j++){
            for(int z=0;z<=siz[b[i]];z++){
                flag2[i][j]+=flag2[i+1][j+z]*dp[b[i]][z]%mod;
                //tott++;
                 /*if(j==1 && z==0 && now==2 && i==cnt){
                    cout<<flag2[i+1][j+z]<<" "<<dp[b[i]][z]<<"\n";
                }*/
            }
            flag2[i][j]%=mod;
        }
    }
    /*if(now==2){
        for(int i=1;i<=cnt;i++){
            for(int j=0;j<=n;j++){
                cout<<flag2[i][j]<<" ";
            }
            cout<<endl;
            cout<<"#"<<endl;
        }
    }*/
    flag3[0][0]=1;
    for(int i=1;i<=cnt;i++){
        for(int j=0;j<=sum1[i-1];j++){
            for(int z=1;z<=siz[b[i]];z++){
                long long tt=flag3[i-1][j]*dp[b[i]][z]%mod;
                if(tt==0)   continue;
                flag3[i][j+z]+=tt;
                if(flag3[i][j+z]>mod)   flag3[i][j+z]-=mod;
                if(flag3[i][j+z]<-mod)  flag3[i][j+z]+=mod;
                tt*=flag2[i+1][j+z];
                if(tt==0)   continue;
                tt%=mod;
                flag4[i][z]+=tt*z%mod;
                if(flag4[i][z]<-mod)    flag4[i][z]+=mod;
                if(flag4[i][z]>mod) flag4[i][z]-=mod;
                //flag3[i][j+z]%=mod;
                //flag4[i][z]%=mod;
                //tott++;
            }
        }
        /*for(int j=0;j<=sum1[i];j++){
            flag3[i][j]%=mod;
        }*/
        /*for(int j=0;j<=siz[b[i]];j++){
            flag4[i][j]%=mod;
        }*/
    }
    for(int i=1;i<=cnt;i++){
        for(int j=0;j<=siz[b[i]];j++){
            dp[now][j+1]+=flag4[i][j];
            if(dp[now][j+1]>mod)    dp[now][j+1]-=mod;
            if(dp[now][j+1]<-mod)   dp[now][j+1]+=mod;
            ans-=(1ll)*flag4[i][j]*sizz[b[i]]%mod;
            if(ans<-mod) ans+=mod;
            if(ans>mod) ans-=mod;
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n;
        int u,v;
        for(int i=1;i<=n;i++){
            inv[i]=quick_pow(i,mod-2);
        }
        for(int i=1;i<n;i++){
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        dfs2(1,0);
        ans%=mod;
        ans=(ans+mod)%mod;
        cout<<ans<<"\n";
        for(int i=1;i<=n;i++){
            for(int j=0;j<=n;j++){
                //cout<<dp[i][j]<<" ";
                dp[i][j]=0;
            }
            //cout<<endl;
        }
        for(int i=1;i<=n;i++){
            G[i].clear();
        }
        ans=0;
        //cout<<tott<<"\n";
        //return 0;
    }
    return 0;
}
