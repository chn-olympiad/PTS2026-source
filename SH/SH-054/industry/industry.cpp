#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n,m;
vector<ll> E[100010];
struct Query{
    ll s,t,x,y,r;
} q[100010];
/*
最近,小绯在自家花园里考古的时候,发现了一些看上去很古老的工业设备。好奇
心旺盛的她心血来潮,决定测试一下这些设备的性能。
于是,她找来了一些传送带,照着花园里一棵桃树的样子,把这些设备连接了起来,
形成了一套工业系统。
至于具体的测试方法,自然是由你回答小绯的询问。相信你不会拒绝的!
 */
void input(){
    cin>>n;
    for(int i=1;i<n;i++){
        ll u,v;
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>q[i].s>>q[i].t>>q[i].x>>q[i].y>>q[i].r;
    }
}

namespace solve1{
    ll ct=1;
    ll calc(ll x,ll y){
        if(x==y) return 1;
        if(x==ct||y==ct) return 2;
        return 3;
    }
    vector<ll> X,Y;
    void solve(){
        input();
        for(int i=2;i<=n;i++){
            if(E[ct].size()<E[i].size()) ct=i;
        }
        for(int i=1;i<=m;i++){
            ll cnt=0;
            if(q[i].x==0) X.push_back(q[i].s);
            else{
                X.push_back(q[i].s);
                if(q[i].s!=q[i].t) X.push_back(q[i].t);
                if(q[i].s!=ct&&ct!=q[i].t&&q[i].s!=q[i].t) X.push_back(ct);
            }
            if(q[i].y==0) Y.push_back(q[i].t);
            else{
                Y.push_back(q[i].t);
                if(q[i].s!=q[i].t) Y.push_back(q[i].s);
                if(q[i].s!=ct&&ct!=q[i].t&&q[i].s!=q[i].t) Y.push_back(ct);
            }
            for(ll x:X){
                for(ll y:Y){
                    if(calc(x,y)<=q[i].r){
                        cnt++;
                    }
                }
            }
            X.clear();Y.clear();
            cout<<cnt<<endl;
        }
    }
}

namespace solve2{
    ll dep[100010],sz[100010],son[100010],top[100010];
    ll fa[100010];
    void dfs1(ll p,ll f){
        dep[p]=dep[f]+1;
        sz[p]=1;fa[p]=f;son[p]=0;
        for(ll nxt:E[p]){
            if(nxt==f) continue;
            dfs1(nxt,p);
            if(sz[son[p]]<sz[nxt]) son[p]=nxt;
            sz[p]+=sz[nxt];
        }
    }
    void dfs2(ll p,ll t){
        top[p]=t;
        if(son[p]) dfs2(son[p],t);
        for(ll nxt:E[p]){
            if(nxt==fa[p]||nxt==son[p]) continue;
            dfs2(nxt,nxt);
        }
    }
    ll lca(ll a,ll b){
        while(top[a]!=top[b]){
            if(dep[top[a]]<dep[top[b]]) swap(a,b);
            a=fa[top[a]];
        }
        if(dep[a]<dep[b]) swap(a,b);
        return b;
    }
    ll len(ll a,ll b){
        return dep[a]+dep[b]-2*dep[lca(a,b)]+1;
    }
    void solve(){
        input();
        dfs1(1,0);
        dfs2(1,1);
        for(int i=1;i<=m;i++){
            if(q[i].x+q[i].y==0){
                if(q[i].s==q[i].t) cout<<1<<endl;
                else cout<<0<<endl;
            }else if(q[i].x+q[i].y==1){
                cout<<1<<endl;
            }else{
                cout<<len(q[i].s,q[i].t)<<endl;
            }
        }
    }
}

namespace bruteforce{
    ll dep[100010],fa[100010];
    ll pts[100010];
    void dfs(ll p,ll f){
        dep[p]=1;fa[p]=f;
        for(ll nxt:E[p]){
            if(nxt==f) continue;
            dfs(nxt,p);
            dep[p]=max(dep[p],dep[nxt]+1);
        }
    }
    bool comp(ll a,ll b);
    ll realcomp(ll a,ll b){
        if(dep[a]>dep[b]) return 1;
        if(dep[a]<dep[b]) return -1;
        vector<ll> sona={},sonb={};
        for(ll nxt:E[a]){
            if(nxt==fa[a]) continue;
            sona.push_back(nxt);
        }
        for(ll nxt:E[b]){
            if(nxt==fa[b]) continue;
            sonb.push_back(nxt);
        }
        if(sona.size()==0&&sonb.size()==0) return 0;
        sort(sona.begin(),sona.end(),comp);
        sort(sonb.begin(),sonb.end(),comp);
        ll minlen=min(sona.size(),sonb.size());
        for(int i=0;i<minlen;i++){
            ll res=realcomp(sona[i],sonb[i]);
            if(res!=0) return res;
        }
        if(sona.size()>sonb.size()) return 1;
        else if(sona.size()<sonb.size()) return -1;
        else return 0;
    }
    bool comp(ll a,ll b){
        ll res=realcomp(a,b);
        if(res>=0) return true;
        else return false;

    }
    ll rk[100010];
    void solve(){
        input();
        for(int i=1;i<=n;i++) pts[i]=i;
        for(int i=1;i<=m;i++){
            dfs(q[i].s,0);
            ll cnt=1;
            for(int j=1;j<=n;j++){
                if(realcomp(j,q[i].t)==1){
                    cnt++;
                }
                if(cnt>q[i].r){
                    cout<<0<<endl;
                    break;
                }
            }
            if(cnt<=q[i].r) cout<<1<<endl;
        }
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ll c;
    cin>>c;
    if(c==1) solve1::solve();
    else if(c==2) solve2::solve();
    else bruteforce::solve();
    fclose(stdin);
    fclose(stdout);
    return 0;
}
/*
上一试,由于你回答小绯的询问得 0 分,被小绯删除,Away From NOI
这一试......
 */
