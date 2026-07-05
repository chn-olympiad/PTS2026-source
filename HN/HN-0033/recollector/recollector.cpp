#include <bits/stdc++.h>
#define int long long
#define Il inline
#define fi first
#define se second
#define vec vector
#define pb push_back
#define IT ::iterator
#define p_q priority_queue

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef unsigned long long ull;
typedef double db;
const int N=5e3,mod=998244353;
const db eps=1e-9;

// bool P1;

Il int qpow(int x,int y){
    int t=1;
    for(;y;y>>=1,x=x*x%mod){
        if(y&1){
            t=t*x%mod;
        }
    }
    return t;
}

int testcase,T,n,g[N+5][N+5],h[N+5],gl[N+5],sz[N+5],f[N+5],tf[N+5],iv[N+5],ans;
vec<int>v[N+5];

Il void Init(){
    ans=0;
    for(int i=1;i<=n;i++){
        v[i].resize(0),gl[i]=0;
        for(int j=0;j<=n;j++){
            g[i][j]=0;
        }
    }
    return;    
}

Il void dfs(int p,int fr){
    sz[p]=1;
    if((int)v[p].size()==1&&fr){
        g[p][1]=1;
        return;
    }
    for(int i:v[p]){
        if(i==fr)continue;
        dfs(i,p);
    }
    for(int i=0;i<=n;i++){
        f[i]=(i==0);
    }
    for(int i:v[p]){
        if(i==fr)continue;
        for(int j=0;j<=sz[p];j++){
            h[j]=f[j],f[j]=0;
        }
        for(int j=0;j<=sz[p];j++){
            for(int k=0;k<=sz[i];k++){
                f[j+k]=(f[j+k]+h[j]*g[i][k]%mod)%mod;
            }
        }
        sz[p]+=sz[i];
    }
    for(int i:v[p]){
        if(i==fr)continue;
        for(int j=0;j<=sz[p];j++){
            tf[j]=f[j];
        }
        for(int j=0;j<=sz[p]-sz[i]-1;j++){
            h[j]=0;
        }
        int ps=sz[i];
        while(!g[i][ps]){
            ps--;
        }
        int tt=qpow(g[i][ps],mod-2);
        for(int j=sz[p]-sz[i];~j;j--){
            h[j]=tf[j+ps]*tt%mod;
            for(int k=0;k<=ps;k++){
                tf[k+j]=(tf[k+j]-h[j]*g[i][k]%mod+mod)%mod;
            }
        }
        for(int j=0;j<=sz[i];j++){
            for(int k=0;k<=sz[p]-sz[i]-1;k++){
                if(!j&&!k)continue;
                int t=g[i][j]*h[k]%mod*j%mod*iv[j+k]%mod;
                gl[i]=(gl[i]+t)%mod,g[p][j+1]=(g[p][j+1]+t)%mod;
            }
        }
    }
    // cout<<"CHECK: "<<p<<'\n';
    // cout<<sz[p]<<'\n';
    // cout<<"f: ";
    // for(int i=0;i<=sz[p];i++){
    //     cout<<f[i]<<' ';
    // }
    // cout<<"\ng: ";
    // for(int i=0;i<=sz[p];i++){
    //     cout<<g[p][i]<<' ';
    // }
    // cout<<'\n';
    return;
}

Il void dfs1(int p,int fr,int ad){
    ans=(ans+ad)%mod;
    for(int i:v[p]){
        if(i==fr)continue;
        dfs1(i,p,(ad+1-gl[i]+mod)%mod);
    }
    return;
}

Il void yuanshenqidong(){
    cin>>n;
    Init();
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y,v[x].pb(y),v[y].pb(x);
    }
    dfs(1,0),dfs1(1,0,0);
    // cout<<"ppp:\n";
    // for(int i=1;i<=n;i++){
    //     cout<<gl[i]<<' ';
    // }
    // cout<<'\n';
    cout<<ans<<'\n';
    // cout<<'\n';
    return;
}

// bool P2;

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // cout<<abs((&P1)-(&P2))/1024/1024;return 0;
    // cout<<"checkans: "<<3*qpow(10,mod-2)%mod<<'\n';
    iv[0]=1;
    for(int i=1;i<=N;i++){
        iv[i]=qpow(i,mod-2);
    }
    cin>>testcase>>T;
    while(T--){
        yuanshenqidong();
    }
    return 0;
}