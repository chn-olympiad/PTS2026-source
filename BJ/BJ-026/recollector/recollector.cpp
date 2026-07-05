#include<bits/stdc++.h>
#define N 6050
#define mod 998244353
#define int long long
using namespace std;
int head[N];
struct node{
    int nxt,to;
}a[N<<2];
int cnt;
void add(int u,int v){
    a[++cnt].nxt=head[u];
    a[cnt].to=v;
    head[u]=cnt;
}
bool vis[N];
int tot=0;
int ans=0;
int co(int x,int y){
    int sum=1;
    while(y){
        if(y&1)sum*=x;
        x*=x;
        y/=2;
        sum%=mod;
        x%=mod;
    }
    return sum;
}
int si[N];
int pos=1;
int dp[N],n;
void dfs3(int u,int fa){
    dp[u]=1;
    int sum=0;
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        dfs3(t,u);
    }
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        sum+=dp[t];
    }
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        if(vis[(i+1)/2]==1){
            dp[u]=dp[t]+1;
            pos=pos*dp[t]%mod*co(sum,mod-2)%mod;
            pos%=mod;
        }
    }
}
void dfs4(int u,int fa){
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        //cout<<"dfs4:"<<u<<" "<<t<<" "<<i<<endl;
        //cout<<vis[(i+1)/2]<<endl;
        if(vis[(i+1)/2]==0){
            ans+=si[t]*pos;
            //cout<<si[t]<<" "<<pos<<endl;
            //cout<<"4ans:"<<ans<<endl;
            ans%=mod;
        }
        dfs4(t,u);
    }
}
void dfs1(int u,int fa){
    si[u]=1;
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        dfs1(t,u);
        si[u]+=si[t];
    }
    return;
}
bool ff=1;
void dfs(int u,int fa){
    int sum=0;
    bool flag=0;
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        if(vis[(i+1)/2]==1)sum++;
       // cout<<"u:"<<u<<" "<<(i+1)/2<<endl;
        flag=1;
    }
    if(flag==1&&sum!=1){
        //cout<<"f!"<<endl;
        //cout<<u<<" "<<fa<<" "<<sum<<endl;
        ff=0;
    }
    for(int i=head[u];i;i=a[i].nxt){
        int t=a[i].to;
        if(t==fa)continue;
        dfs(t,u);
    }
}
int cc[N];
int kh;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n;
        ans=0;
        cnt=0;
        tot=0;
        kh=0;
        for(int i=1;i<=n+5;i++){
            head[i]=0;
            si[i]=0;
        }
        bool flagA=1;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            if(!(u==i&&v==i+1))flagA=0;
            add(u,v);
            add(v,u);
        }
        dfs1(1,0);
        if(flagA==1){
            cout<<0<<endl;
        }else{
            for(int i=0;i<(1<<(n-1));i++){
                for(int j=1;j<=n;j++){
                    vis[j]=0;
                }
                for(int j=1;j<n;j++){
                    if((i&(1<<(j-1)))!=0){
                        vis[j]=1;
                    }
                }
                pos=1;
                for(int i=1;i<=n;i++)dp[i]=0;
                ff=1;
                /*
                for(int j=1;j<n;j++){
                    cout<<vis[j]<<" ";
                }
                cout<<endl;*/
                dfs(1,0);
                if(ff){
                    pos=1;
                    //cout<<"ok:"<<endl;
                    dfs3(1,0);
                    dfs4(1,0);
                    //cout<<pos<<" "<<ans<<endl;
                }
            }
            cout<<ans<<endl;
        }
    }
    return 0;
}

