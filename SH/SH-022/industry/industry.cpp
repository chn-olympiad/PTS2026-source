#include<bits/stdc++.h>
#define N 100001
#define Le 21
#define INF 1e18
using namespace std;
typedef long long ll;
ll n,nQ,nE,hd[N],dgr[N],rt,ans[N],tot,timer,tI[N],tO[N],L,p[N][Le],d[N],mxd[N],id[N],a[N],s[N],cmxd[N];
struct Edge{
    ll t,nxt;
} es[2*N];
struct Query{
    ll s,t,os,ot,r,id;
} q[N];
struct Querr{
    ll u,s,t,r,id;
} q2[3*N];
vector<Query> vecQ[N];
vector<ll> vec[N];
multiset<ll> se[N];
multiset<ll>::iterator it,it2;
bool cmp(const ll&a,const ll&b){
    for(it=se[a].begin(),it2=se[b].begin();it!=se[a].end()&&it2!=se[b].end();it++,it2++)
        if((*it)!=(*it2)) return (*it)>(*it2);
    return (it==se[a].end()&&it2!=se[b].end());
}
void add_edge(ll u,ll v){
    es[++nE]=(Edge){v,hd[u]};
    hd[u]=nE;
}
void dfs_tr(ll u,ll fa){
    tI[u]=++timer; p[u][0]=fa; d[u]=d[fa]+1; mxd[u]=1; cmxd[u]=-INF;
    for(ll i=1;i<=L;i++) p[u][i]=p[p[u][i-1]][i-1];
    for(ll i=hd[u],v;i;i=es[i].nxt){
        v=es[i].t; if(v==fa) continue;
        dfs_tr(v,u);
        ll nd=mxd[v]+1,cnd=cmxd[v]+1;
        if(nd>=mxd[u]){
            mxd[u]=nd;
            cmxd[u]=max(cnd,mxd[u]);
        }else cmxd[u]=max(nd,cmxd[u]);
    }
    tO[u]=timer;
}
bool up(ll u,ll v){
    return !u||tI[u]<=tI[v]&&tO[v]<=tO[u];
}
ll lca(ll u,ll v){
    if(up(u,v)) return u;
    if(up(v,u)) return v;
    for(ll i=L;i>=0;i--)
        if(!up(p[u][i],v)) u=p[u][i];
    return p[u][0];
}
ll dst(ll u,ll v){
    return d[u]+d[v]-2*d[lca(u,v)]+1;
}
void px(ll t){
    for(ll iU=0;iU<vec[t].size();iU++){
        ll u=vec[t][iU];
        if(mxd[u]!=t) continue;
        se[u].clear();
        for(ll i=hd[u],v;i;i=es[i].nxt){
            v=es[i].t; if(p[u][0]==v) continue;
            se[u].insert(-id[v]);
        }
    }
    sort(vec[t].begin(),vec[t].end(),cmp);
    for(ll iU=0;iU<vec[t].size();iU++){
        ll u=vec[t][iU];
        if((!tot)||cmp(a[tot],u)){
            a[++tot]=u; id[u]=tot;
            s[tot]=s[tot-1]+1;
        }else{
            id[u]=tot;
            s[tot]++;
        }
    }
}
void bck(ll t){
    while(mxd[a[tot]]>=t&&tot){
        s[tot]=a[tot]=0;
        tot--;
    }
}
void input(){
    scanf("%lld",&n);
    for(ll i=1;i<n;i++){
        ll u,v; scanf("%lld %lld",&u,&v);
        add_edge(u,v); add_edge(v,u);
        dgr[u]++; dgr[v]++;
    }
    scanf("%lld",&nQ);
    for(ll i=1;i<=nQ;i++) scanf("%lld %lld %lld %lld %lld",&q[i].s,&q[i].t,&q[i].os,&q[i].ot,&q[i].r);
}
void solveF(){
    for(ll i=1;i<=n;i++)
        if(dgr[i]==n-1){
            rt=i;
            break;
        }
    for(ll i=1;i<=nQ;i++)
        if(q[i].os){
            q2[++tot]=(Querr){q[i].s,(q[i].ot?q[i].s:q[i].t),q[i].t,q[i].r,i};
            q2[++tot]=(Querr){q[i].t,(q[i].ot?q[i].s:q[i].t),q[i].t,q[i].r,i};
            if(q[i].s!=rt&&q[i].t!=rt) q2[++tot]=(Querr){rt,(q[i].ot?q[i].s:q[i].t),q[i].t,q[i].r,i};
        }else q2[++tot]=(Querr){q[i].s,(q[i].ot?q[i].s:q[i].t),q[i].t,q[i].r,i};
    for(ll i=1;i<=tot;i++){
        if(q2[i].s==q2[i].t){
            if(q2[i].u==rt){
                if(q2[i].s==rt) ans[q2[i].id]++;
                else ans[q2[i].id]+=(q2[i].r>=2);
            }else{
                if(q2[i].s==q2[i].u) ans[q2[i].id]++;
                else if(q2[i].s==rt) ans[q2[i].id]+=(q2[i].r>=2);
                else ans[q2[i].id]+=(q2[i].r>=3);
            }
        }else if(q2[i].u==rt){
            ans[q2[i].id]++;
            if(q2[i].s!=rt) ans[q2[i].id]+=(q2[i].r>=2);
            if(q2[i].t!=rt) ans[q2[i].id]+=(q2[i].r>=2);
        }else{
            ans[q2[i].id]+=(q2[i].r>=2);
            if(q2[i].s!=rt) ans[q2[i].id]+=(q2[i].s==q2[i].u?1:q2[i].r>=3);
            if(q2[i].t!=rt) ans[q2[i].id]+=(q2[i].t==q2[i].u?1:q2[i].r>=3);
        }
    }
    for(ll i=1;i<=nQ;i++) printf("%lld\n",ans[i]);
}
void solve1(){
    L=log(n)/log(2)+1;
    dfs_tr(1,0);
    for(ll i=1;i<=nQ;i++)
        if(q[i].os&&q[i].ot) printf("%lld\n",dst(q[i].s,q[i].t));
        else if(q[i].os||q[i].ot) printf("1\n");
        else printf("%d\n",(q[i].s==q[i].t));
}
void solve(){
    L=log(n)/log(2)+1;
    for(ll i=1;i<=nQ;i++){
        timer=0;
        dfs_tr(q[i].s,0);
        for(ll j=1;j<=n;j++) id[j]=0,vec[j].clear(),se[j].clear();
        for(ll j=1;j<=n;j++) vec[mxd[j]].push_back(j);
        bck(0);
        for(ll t=1;t<=n;t++) px(t);
        ll v=s[tot]-s[id[q[i].t]]+1;
        if(v<=q[i].r) printf("1\n");
        else printf("0\n");
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ll c; scanf("%lld",&c);
    input();
    if(c==1)
        solveF();
    else if(c==2)
        solve1();
    else
        solve();
    return 0;
}