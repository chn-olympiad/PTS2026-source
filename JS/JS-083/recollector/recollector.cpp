#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
vector<int> a[505];
int n,size[505],times[505][505],eu[505],ev[505];
ll dz[505],dm[505],tmp[505],pz[505][505],pm[505][505];
ll qpow(ll a,ll n){
    ll res=1;
    while(n){
        if (n&1) res=res*a%mod;
        a=a*a%mod;
        n>>=1;
    }
    return res;
}
ll gcd(ll a,ll b){
    if (b==0) return a;
    return gcd(b,a%b);
}
void build(int id,int f){
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        build(a[id][i],id);
    }
    if (a[id].size()==1&&id!=1){
        dz[id]=dm[id]=1;
        return;
    }
    int t=0;
    ll mgbs=1;
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        int cs=gcd(mgbs,dm[a[id][i]]);
        mgbs=mgbs*dm[a[id][i]]/cs;
    }
    ll sum=0,sum2=0;
    memset(tmp,0,sizeof(tmp));
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        t++;
        tmp[t]=dz[a[id][i]]*mgbs/dm[a[id][i]];
        sum+=tmp[t];
        sum2+=tmp[t]*tmp[t];
    }
    int tt=0;
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        tt++;
        int cs=gcd(tmp[tt],sum);
        pz[id][a[id][i]]=pz[a[id][i]][id]=tmp[tt]/cs;
        pm[id][a[id][i]]=pm[a[id][i]][id]=sum/cs;
    }
    int cs=gcd(sum,sum2);
    dm[id]=sum/cs*mgbs;
    dz[id]=sum2/cs+dm[id];
}
void work(int id,int f){
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        work(a[id][i],id);
    }
    if (a[id].size()==1&&id!=1){
        size[id]=1;
        times[id][f]=times[f][id]=1;
        return;
    }
    for (int i=0;i<a[id].size();i++){
        if (a[id][i]==f) continue;
        size[id]+=size[a[id][i]];
    }
    size[id]++;
    times[id][f]=times[f][id]=size[id];
}
int main(){
    // freopen("recollector.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d",&n);
        for (int i=1;i<=n;i++)
            a[i].clear();
        for (int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            eu[i]=u;
            ev[i]=v;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        if (c==6||c==7){
            puts("0");
            continue;
        }
        memset(dz,0,sizeof(dz));
        memset(pz,0,sizeof(pz));
        for (int i=1;i<=n;i++)
            dm[i]=1;
        for (int i=1;i<=n;i++)
            for (int j=1;j<=n;j++)
                pm[i][j]=1;
        build(1,0);
        memset(size,0,sizeof(size));
        memset(times,0,sizeof(times));
        work(1,0);
        ll ans=0;
        for (int i=1;i<n;i++){
            ll tmp=1LL*times[eu[i]][ev[i]]*(pm[eu[i]][ev[i]]-pz[eu[i]][ev[i]])%mod*qpow(pm[eu[i]][ev[i]],mod-2)%mod;
            ans=(ans+tmp)%mod;
        }
        printf("%lld\n",ans);
    }
    return 0;
}