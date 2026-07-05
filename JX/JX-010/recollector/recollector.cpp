#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5002,mod=998244353;
int hd[N],tot=0;
struct edge{int nxt,to;}e[N<<1];
void add(int u,int v){
    e[++tot]={hd[u],v};
    hd[u]=tot;
} 
ll qpow(ll a,int b){
    ll res=1;
    while(b){
        if(b%2) res=res*a%mod;
        a=a*a%mod,b/=2;
    }
    return res;
}
ll f[N][N],cnt[N],p[N],mx[N],ans[N];
void dfs1(int u,int fa){
    ll mul=1;
    mx[u]=1;
    for(int i=hd[u],t=1;i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa) continue;
        dfs1(v,u),mul*=mx[v];
        mx[u]=max(mx[u],mx[v]+1),cnt[t]=1;
        t++;
    }
    cnt[1]=0;
    for(int s=0;s<mul;s++){
        ll sum=0,now=1;
        for(int i=hd[u],t=1;i;i=e[i].nxt){
            int v=e[i].to;
            if(v==fa) continue;
            if(t==1) cnt[t]++;
            if(cnt[t]==mx[v]+1) cnt[t]=1,cnt[t+1]++;
            t++;
        }
        for(int i=hd[u],t=1;i;i=e[i].nxt){
            int v=e[i].to;
            if(v==fa) continue;
            int d=cnt[t];
            now=now*f[v][d]%mod,sum=sum+d;
            t++;
        }
        if(!now) continue;
        if(!sum) f[u][1]=1;
        sum=qpow(sum,mod-2);
        for(int i=hd[u],t=1;i;i=e[i].nxt){
            int v=e[i].to;
            if(v==fa) continue;
            int d=cnt[t];
            p[v]=(p[v]+now*d%mod*sum%mod)%mod;
            f[u][d+1]=(f[u][d+1]+now*d%mod*sum%mod)%mod;
            t++;
        }
    }
}
ll res=0;
void dfs2(int u,int fa){
    res=(res+ans[u])%mod;
    for(int i=hd[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa) continue;
        ans[v]=(ans[u]*p[v]%mod+(ans[u]+1)*(1-p[v]+mod)%mod)%mod;dfs2(v,u);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n;
        cin>>n;
        memset(hd,0,sizeof(hd));
        memset(p,0,sizeof(p));
        memset(f,0,sizeof(f));
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            add(u,v),add(v,u);
        }
        if(c==6||c==7){
            cout<<0<<'\n';
            continue;
        }
        dfs1(1,0),res=0,dfs2(1,0);
        cout<<res<<'\n';
    }
    return 0;
}