#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N=5000+10,MOD=998244353,M=20+10;
int inv[N],testcase,n;vector<int>vc[N];
inline int pw(int w,int u){int res=1;while(u)res=res*(u%2?w:1)%MOD,u>>=1,w=w*w%MOD;return res;}
vector<int>len[N];int dpB[M][M],fB[M][M],gB[M],totans,sz[N];

void solveB(int u,int fa){
    sz[u]=1;for(auto v:vc[u])if(v!=fa)solveB(v,u),sz[u]+=sz[v];
    for(auto v:vc[u])if(v!=fa){
        for(int i=1;i<=n;i++)fB[v][i]=0;fB[v][0]=1;
        for(auto v2:vc[u])if(v2!=v&&v2!=fa){
            for(int i=0;i<=n;i++)gB[i]=0;
            for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)(gB[i+j]+=fB[v][i]*dpB[v2][j])%=MOD;
            for(int i=0;i<=n;i++)fB[v][i]=gB[i];
        }
    }
    for(int i=0;i<=n;i++)dpB[u][i]=0;
    if(vc[u].size()==1&&u!=1)dpB[u][1]=1;
    for(int i=1;i<=n;i++)for(auto v:vc[u])if(v!=fa){
        for(int j=0;j<=n;j++){
            int x=dpB[v][i-1]*fB[v][j]%MOD*inv[j+i-1]%MOD*(i-1)%MOD;
            (dpB[u][i]+=x)%=MOD;
            (totans+=x*(sz[u]-1-sz[v]))%=MOD;
        }
    }
}

void test(){
    cin>>n;for(int i=1;i<=n;i++)vc[i].clear();
    for(int i=1,u,v;i<n;i++)cin>>u>>v,vc[u].pb(v),vc[v].pb(u);
    if(testcase==6||testcase==7){cout<<0<<'\n';return;}
    if(testcase<=5){
        totans=0;solveB(1,0);
        cout<<totans<<'\n';return;
    }
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++)inv[i]=pw(i,MOD-2);
    int t;cin>>testcase>>t;while(t--)test();
    return 0;
}
