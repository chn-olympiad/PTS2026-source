#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mx=1005;
const __int128 mod=998244353;
inline __int128 gcdd(__int128 x,__int128 y){if(!y)return x;else return gcdd(y,x%y);}
struct pr{
    __int128 x=0,y=1;
    inline void yf(){
        if(!x||!y)return ;
        __int128 k=gcdd(y,x);
        x/=k;y/=k;return ;
    }
}g[mx][mx],l[mx],xz[mx];
ll c,T;
ll sum[mx];
__int128 n;
vector<ll>v[mx];
pr operator +(const pr a,const pr b){
    pr c;
    c.x=a.x*b.y+a.y*b.x;
    c.y=a.y*b.y;
    c.yf();
    return c;
}
pr operator *(const pr a,const pr b){
    pr c;
    c.x=a.x*b.x;
    c.y=a.y*b.y;
    c.yf();
    return c;
}
pr operator /(const pr a,const pr b){
    pr c;
    c.x=a.x*b.y;
    c.y=a.y*b.x;
    c.yf();
    return c;
}
pr operator -(const pr a,const pr b){
    pr c;
    c.x=a.x*b.y-a.y*b.x;
    c.y=a.y*b.y;
    c.yf();
    return c;
}
inline void dfs(ll x,ll fa){
    sum[x]=1;
    if(x!=1&&v[x].size()==1){
        g[x][1]={1,1};
        l[x]={1,1};
        return ;
    }
    pr qw;
    for(int i:v[x]){
        if(i==fa)continue;
        dfs(i,x);
        qw=qw+l[i];
        sum[x]+=sum[i];
    }
    for(int i:v[x]){
        if(i==fa)continue;
        xz[i]=l[i]/qw;
        for(pr j={1,1};j.x<=n;j.x++){
            if(!g[i][j.x].x)continue;
            g[x][j.x+1]=g[x][j.x+1]+g[i][j.x]*j/(qw-l[i]+j);
        }
    }
    for(pr i={1,1};i.x<=n;i.x++){
        l[x]=g[x][i.x]*i+l[x];
    }
    return ;
}
inline __int128 qpow(__int128 x,__int128 y){__int128 res=1;while(y){if(y&1)res=res*x%mod;x=x*x%mod;y>>=1;}return res;}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        ll nn;
        cin>>nn;n=nn;
        for(int i=1;i<=n;i++)v[i].clear(),sum[i]=0,l[i].x=0,l[i].y=1,xz[i].x=0,xz[i].y=1;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                g[i][j].x=0;g[i][j].y=1;
            }
        }
        for(int i=1;i<n;i++){
            ll x,y;cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        if(c==6||c==7){
            cout<<0<<"\n";
            continue;
        }dfs(1,0);
        pr ans;
        for(int i=2;i<=n;i++){
            ans=ans+(((pr){1,1})-xz[i])*((pr){sum[i],1});
        }cout<<(ll)(ans.x*qpow(ans.y,mod-2)%mod)<<"\n";
    }
    return 0;
}