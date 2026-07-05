#include<bits/stdc++.h>
using namespace std;
using i64=long long;
template<class T>
void Cmax(T &x,T y){ x=(x>y?x:y); }
const int N=5005,MOD=998244353;
i64 Qpow(i64 a,int b=MOD-2){
    i64 res=1;
    for(;b;b>>=1,a=a*a%MOD)
        if(b&1) res=res*a%MOD;
    return res;
}
int sid,n,siz[N],dep[N];
i64 ans,inv[N];
vector<int> G[N];
using Data=vector<i64>;
Data f[N];
Data operator*(const Data& v1,const Data& v2){
    int n1=v1.size(),n2=v2.size(),n=n1+n2-1;
    Data res(n);
    for(int i=0;i<n1;++i)
        for(int j=0;j<n2;++j) (res[i+j]+=v1[i]*v2[j])%=MOD;
    return res;
}
Data operator/(Data v1,const Data& v2){
    int n1=v1.size(),n2=v2.size(),n=n1-n2+1;
    Data res(n);
    for(int i=n-1;i>=0;--i){
        res[i]=v1[i+n2-1]*Qpow(v2[n2-1])%MOD;
        for(int j=0;j<n2;++j) (v1[i+j]-=res[i]*v2[j])%=MOD;
    }
    return res;
}
void DFS(int u,int fu){
    Data g(1,1);
    siz[u]=dep[u]=1;
    for(int v:G[u]){
        if(v==fu) continue;
        DFS(v,u),siz[u]+=siz[v],Cmax(dep[u],dep[v]+1);
        g=g*f[v];
    }
    if(u!=1) (ans+=siz[u])%=MOD;
    f[u]=Data(dep[u]+1,0);
    if(siz[u]==1){
        f[u][1]=1;
        return ;
    }
    for(int v:G[u]){
        if(v==fu) continue;
        Data h=g/f[v];
        for(int i=0;i<=dep[v];++i){
            for(int j=0;j<h.size();++j){
                i64 P=f[v][i]*h[j]%MOD*i%MOD*inv[i+j]%MOD;
                (ans-=P*siz[v])%=MOD;
                (f[u][i+1]+=P)%=MOD;
            }
        }
    }
}
void Work(){
    cin>>n;
    for(int i=1;i<=n;++i) G[i].clear();
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0,DFS(1,0);
    printf("%lld\n",(ans+MOD)%MOD);
}
void Init(){
    inv[1]=1;
    for(int i=2;i<N;++i) inv[i]=inv[MOD%i]*(MOD-MOD/i)%MOD;
}
int main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    Init();
    int T;
    cin>>sid>>T;
    while(T--) Work();
    fclose(stdin),fclose(stdout);
    return 0;
}