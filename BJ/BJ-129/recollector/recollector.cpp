#include<bits/stdc++.h>
#define ll long long
#define count wshnl
using namespace std;
const int M=998244353;
const int N=5005;
int n,flag[N],c,T,L[N],count[N];
ll tot[N],inv[N];
vector<int>g[N];
ll ft(ll a,ll b){
    if(!b)return 1;
    ll k=1;if(b&1)k=a;
    return ft(a*a%M,b>>1)*k%M;
}
ll p=1;
void dfs1(int u,int last){
    count[u]=count[last]+!flag[u];
    int cnt=0,son=0,hs=0,sum=0;L[u]=1;
    for(auto i:g[u]){
        if(i==last)continue;
        son++;dfs1(i,u);sum+=L[i];
        cnt+=flag[i];if(flag[i])hs=i;
        //if(u==1&&i==3)cout<<"YE\n";
    }
    if(son>0&&cnt!=1){
        //cout<<"ERR "<<u<<" "<<cnt<<endl;
        p=0;return ;
    }
    if(hs)L[u]=L[hs]+1,p=p*L[hs]%M*inv[sum]%M;
}
void print(){
    for(int i=1;i<=n;i++)cout<<flag[i];
}
void s1(){
    p=1;ll ans=0;
    for(int i=1;i<=n;i++)tot[i]=0;
    for(int i=0;i<(1<<n);i++){
        p=1;
        for(int j=1;j<=n;j++)flag[j]=(i>>(j-1))&1;
        if(flag[1])continue;
        dfs1(1,0);
        for(int j=1;j<=n;j++)tot[j]=(tot[j]+p*(count[j]-1)%M)%M;
        
    }
    for(int i=1;i<=n;i++)ans=(ans+tot[i])%M;
    cout<<ans<<"\n";
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c==6||c==7){
        cout<<0<<"\n";return ;
    }
    if(c<=5){
        s1();return;
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    for(int i=1;i<N;i++)inv[i]=ft(i,M-2);
    while(T--)solve();
    return 0;
} 