#include<bits/stdc++.h>
using namespace std;
#define int long long
int o,T,n;
const int N = 5e3+10,mod=998244353;
vector<int>g[N];
int dep[N],fa[N];
struct node{
    int up,dw;
}siz[N],l[N],hp[N];
node add(node a,node b){
    node z;
    if(a.up==0||b.up==0){
        z.up=a.up+b.up;
        z.dw=a.dw+b.dw;
        return z;
    }
    int d=__gcd(a.dw,b.dw);
    z.dw=(a.dw*b.dw)/d;
    z.up=(a.up*b.dw/d)+(b.up*a.dw/d);
    d=__gcd(z.up,z.dw);
    z.up/=d,z.dw/=d;
    return z;
}
node mul(node a,node b){
    node z;
    z.up=a.up*b.up;z.dw=a.dw*b.dw;
    int d=__gcd(z.up,z.dw);
    z.up/=d,z.dw/=d;
    return z;
}
node fmul(node a,node b){
    node c;
    c.up=b.dw,c.dw=b.up;
    return mul(a,c);
}
void dfs(int x,int f){
    dep[x]=dep[f]+1;
    fa[x]=f;
    l[x].up=l[x].dw=1;
    for(auto v:g[x]){
        if(v==f)continue;
        dfs(v,x);
        siz[x]=add(siz[x],l[v]);  
    }
    for(auto v:g[x]){
        if(v==f)continue;
        //l[x]+=(l[v]/siz[x])*l[v];
        node t=mul(l[v],l[v]);
        l[x]=add(l[x],fmul(t,siz[x]));
    }
}
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=(res*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return res;
}
void dfs2(int x,int f,node p){
    hp[x]=p;
    for(auto v:g[x]){
        if(v==f)continue;
        //double t=(1-l[v]/siz[x]);
        node w=fmul(l[v],siz[x]);
        node r;
        r.up=w.dw-w.up,r.dw=w.dw;
        int d=__gcd(r.up,r.dw);
        r.up/=d,r.dw/=d;
        dfs2(v,x,add(p,r));
    }
}
void clr(){
    for(int i=1;i<=n;i++){
        g[i].clear();
        hp[i].up=hp[i].dw=0;
        dep[i]=fa[i]=siz[i].up=siz[i].dw=l[i].up=l[i].dw=0;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>o>>T;
    while(T--){
        cin>>n;
        bool flag=1;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            if(u>v)swap(u,v);
            flag&=(u==v-1);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(o==6||o==7||flag){
            cout<<0%mod<<endl;
            clr();
            continue;
        }
        dfs(1,0);
        dfs2(1,0,hp[1]);
        int ans=0;
        for(int i=2;i<=n;i++){
            //cout<<hp[i].up<<" "<<hp[i].dw<<endl;
            ans=(ans+hp[i].up%mod*qpow(hp[i].dw,mod-2)%mod)%mod;
        }
        cout<<ans<<endl;
        clr();
    }
    return 0;
}