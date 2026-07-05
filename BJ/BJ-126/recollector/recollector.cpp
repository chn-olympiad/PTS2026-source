#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
#define int long long
const int maxn=5050,mod=998244353;
int c,T,n,xxx,yyy;vector<int>v[maxn];
int inv[maxn<<1],dep[maxn],hei[maxn],siz[maxn],dp[maxn][maxn],dp2[maxn][maxn],dp3[maxn],lsdp2[maxn],answ,ans2;
int pw(int bs){
    int pr=mod-2,nbs=bs,npr=1,ans=1;
    while(pr){
        if(pr&npr)(ans*=nbs)%=mod,pr^=npr;
        (nbs*=nbs)%=mod,npr*=2;
    }
    return ans;
}
struct node{
    int len,d[maxn];
}a[maxn<<2],b[maxn<<2];
void dfs(int now,int fa){
    dep[now]=dep[fa]+1,hei[now]=1;siz[now]=dp2[now][0]=1;
    for(int u:v[now])if(u!=fa){
        dfs(u,now);
        for(int i=0;i<=siz[now]-1;i++)for(int j=0;j<=siz[u];j++)(dp3[i+j]+=dp2[now][i]*dp[u][j])%=mod;
        siz[now]+=siz[u],hei[now]=max(hei[now],hei[u]+1);
        for(int i=0;i<=siz[now];i++)dp2[now][i]=dp3[i],dp3[i]=0;
    }
    if(siz[now]==1){return dp[now][1]=1,void();}
    for(int u:v[now])if(u!=fa){
        ans2=0;
        //for(int i=0;i<=siz[now]-1-siz[u];i++)for(int j=0;j<=siz[u];j++)dp2[i+j]=((dp2[i+j]-dp2[i]*dp[u][j])%mod+mod)%mod;
        for(int i=0;i<=siz[now];i++)lsdp2[i]=dp2[now][i];
        for(int i=siz[now];i>=hei[u];i--){
            if(lsdp2[i]){
                int div=lsdp2[i]*pw(dp[u][hei[u]])%mod;
                dp3[i-hei[u]]=div;for(int j=i;j>=i-hei[u];j--)lsdp2[j]=((lsdp2[j]-div*dp[u][hei[u]-i+j])%mod+mod)%mod;
            }
            else dp3[i-hei[u]]=0;
        }
        for(int i=1;i<=siz[u];i++)for(int j=0;j<=siz[now]-siz[u];j++){
            int gl=dp[u][i]*dp3[j]%mod*i%mod*inv[i+j];
            (dp[now][i+1]+=gl)%=mod,(ans2+=gl)%=mod;
        }
        (answ+=(mod+1-ans2)*siz[u])%=mod;
    }
    memset(dp3,0,sizeof(dp3));
    //for(int i=1;i<=siz[now];i++)cout<<dp[now][i]<<" ";cout<<"\n";
    //cout<<now<<" "<<dep[now]<<" "<<siz[now]<<" "<<hei[now]<<" "<<ans2<<" "<<dp[now][1]<<dp[now][2]<<dp[now][3]<<dp[now][4]<<"\n";
    //(answ+=((now==1?v[now].size():v[now].size()-1)+mod-ans2)*siz[now])%=mod;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>c>>T;
    for(int i=1;i<=10050;i++)inv[i]=pw(i);
    while(T--){
        cin>>n;
        for(int i=1;i<n;i++)cin>>xxx>>yyy,v[xxx].push_back(yyy),v[yyy].push_back(xxx);
        dfs(1,0);
        cout<<answ<<"\n";
        for(int i=1;i<=n;i++)v[i].clear();
        answ=0;memset(dp,0,sizeof(dp));//cout<<31*inv[9]%mod<<" "<<5*inv[18]%mod<<" "<<2*inv[9]%mod;;
    }
    return 0;
}