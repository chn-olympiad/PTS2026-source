#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll P=998244353;
ll qpow(ll a,ll b){
    ll r=1;
    for(;b;b>>=1,a=a*a%P)if(b&1)r=r*a%P;
    return r;
}
ll n,E[5050],t,l[5050],sz[5050],linv[5050];
vector<int>G[5050];
map<ll,ll>L[5050],T,U;
void dfs(int u,int p){
    sz[u]=1,l[u]=1;E[u]=0;linv[u]=0;
    ll tot=0,x=0,N=0;
    for(int v:G[u])if(v!=p){
        dfs(v,u);
        sz[u]+=sz[v];
        tot+=l[v];
        N++;
    }
    U.clear();
    for(int v:G[u])if(v!=p){
        L[u].clear();
        L[u][0]=1;
        for(int w:G[u])if(w!=p&&w!=v){
            T.clear();
            for(auto i1:L[u])
            for(auto i2:L[w]){
                ll l1=i1.first,l2=i2.first;
                ll p1=i1.second,p2=i2.second;
                T[l1+l2]+=(p1*p2%P),T[l1+l2]%=P;
            }L[u].swap(T);
        }for(auto i0:L[v])for(auto i1:L[u]){
            ll l1=i1.first,p1=i1.second;
            ll l0=i0.first,p0=i0.second;
            E[u]=(E[u]+sz[v]*(P-l0*qpow(l0+l1,P-2)%P*p0%P*p1%P)%P)%P;
            (U[l0+1]+=l0*qpow(l0+l1,P-2)%P*p0%P*p1%P)%=P;
        }
        E[u]=(E[u]+E[v])%P;
        E[u]=(E[u]+sz[v])%P;
    }
    tot=qpow(tot,P-2);

    L[u].clear();

    if(!N)U[1]=1;
    L[u].swap(U);
    for(int v:G[u])if(v!=p){
        (l[u]+=tot*l[v]%P*l[v]%P)%=P;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll c;
    cin>>c>>t;while(t--){
        cin>>n;
        for(int i=1,u,v;i<n;i++)cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
        dfs(1,0);
        cout<<E[1]<<endl;
        for(int i=1;i<=n;i++)G[i].clear(),L[i].clear();
    }
    return 0;
}
