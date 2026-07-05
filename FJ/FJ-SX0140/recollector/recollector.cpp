#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=5010,mod=998244353;
ll a[N*2],b[N*2],h[N],top;
void A(ll u,ll v){
    a[++top]=h[u];
    b[top]=v;
    h[u]=top;
}
ll M(ll a,ll b){
    ll s=1;
    while(b){
        if(b&1)
            s=s*a%mod;
        a=a*a%mod;
        b>>=1;}
    return s;
}
ll n;
ll d[N],d2[N],su[N],si[N],ans;
ll f[N][N],f2[N][N];
void B1(ll u,ll fa){
    d[u]=0,si[u]=1,d2[u]=1e9;
    for(ll e=h[u];e;e=a[e]){
        ll v=b[e];
        if(v==fa)
            continue;
        B1(v,u);
        d[u]=max(d[u],d[v]);
        d2[u]=min(d2[u],d2[v]);
        si[u]+=si[v];}
    d[u]+=1;
    if(d2[u]==1e9)
        d2[u]=0;
    d2[u]+=1;
    return ;

}
ll k[N],k2[N];
void B(ll u,ll fa){
    ll sum=0;
    bool o=0;
    for(ll e=h[u];e;e=a[e]){
        ll v=b[e];
        if(v==fa)
            continue;
        B(v,u);
        o=1;}
    if(!o){
        f[u][1]=1;
        return ;}
    k[0]=1;
    ll bot=0,top=0;
    for(ll e=h[u];e;e=a[e]){
        ll v=b[e];
        if(v==fa)
            continue;
        while(f[v][d2[v]]==0&&d2[v]<=d[v])
            d2[v]++;
        for(ll i=d2[v];i<=d[v];i++)
            for(ll j=bot;j<=top;j++)
                k2[j+i]=(k2[j+i]+k[j]*f[v][i]%mod)%mod;
        bot+=d2[v],top+=d[v];
        for(ll j=bot-d2[v];j<=bot;j++)
            k[j]=0;
        for(ll j=bot;j<=top;j++)
            k[j]=k2[j],k2[j]=0;}
    for(ll e=h[u];e;e=a[e]){
        ll v=b[e];
        if(v==fa)
            continue;
        ll s2=0;
        for(ll j=bot-d2[v];j<=bot;j++)
            k2[j]=0;
        for(ll j=bot;j<=top;j++)
            k2[j]=k[j];
        for(ll j=bot-d2[v];j<=top-d[v];j++){
            k2[j]=k2[j+d2[v]]*M(f[v][d2[v]],mod-2)%mod;
            for(ll i=d2[v];i<=d[v];i++)
                k2[j+i]=(k2[j+i]-k2[j]*f[v][i]%mod+mod)%mod;}
        for(ll i=d2[v];i<=d[v];i++){
            for(ll j=bot-d2[v];j<=top-d[v];j++)
               f2[v][i]=(f2[v][i]+M((j+i)%mod,mod-2)*i%mod*k2[j]%mod)%mod;
            f2[v][i]=f2[v][i]*f[v][i]%mod;
            s2+=f2[v][i];
            s2%=mod;
            f[u][i+1]=(f[u][i+1]+f2[v][i])%mod;}
        ans+=(1-s2+mod)%mod*si[v]%mod;
        ans%=mod;
        }
    for(ll i=1;i<=n;i++)
        su[i]=k[i]=k2[i]=0;
}
ll t;
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.txt","w",stdout);
    ll oo;
    scanf("%lld %lld",&oo,&t);
    // cin>>oo>>t;
    while(t--){
        scanf("%lld",&n);
        // cin>>n;
        for(ll i=1;i<=n;i++)
            d[i]=si[i]=su[i]=h[i]=0;
        top=0;
        for(ll i=1;i<=n;i++)
            for(ll j=1;j<=n;j++)
                f[i][j]=f2[i][j]=0;
        ans=0;
        for(ll i=1;i<n;i++){
            ll u,v;
            scanf("%lld %lld",&u,&v);
            // cin>>u>>v;
            A(u,v);
            A(v,u);}
        B1(1,0);
        B(1,0);
        // for(ll i=1;i<=n;i++){
        //     for(ll j=1;j<=n;j++)
        //         cout<<f[i][j]<<" ";
        //     cout<<endl;}
        // for(ll i=1;i<=n;i++){
        //     for(ll j=1;j<=n;j++)
        //         cout<<f2[i][j]<<" ";
        //     cout<<endl;}
        // cout<<ans<<endl;
        printf("%lld\n",ans);
        }
    return 0;
}