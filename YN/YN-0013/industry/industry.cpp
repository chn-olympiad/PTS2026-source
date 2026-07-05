#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N = 1e5+5;
ll id,n,m,in[N],ans,root,dep[N],fa[N][21];
vector<ll>e[N],son[N];
map<pair<ll,pair<ll,ll> >,ll>mp;
void solve(ll x,ll y,ll r){
    if(mp[make_pair(x,make_pair(y,r))]==1) return;
    mp[make_pair(x,make_pair(y,r))]=1;
    ll rnk;
    if(x==root){
        if(y==root) rnk = 1;
        else rnk = 2;
    } else{
        if(y==root) rnk = 2;
        else if(y==x) rnk = 1;
        else rnk = 3;
    }
    if(rnk<=r) ans++;
}
void dfs(ll x,ll f){
    dep[x] = dep[f]+1, fa[x][0] = f;
    for(ll i = 1; i<=20; i++) fa[x][i] = fa[fa[x][i-1]][i-1];
    for(ll i = 0; i<e[x].size(); i++){
        ll v = e[x][i];
        if(v==f) continue;
        dfs(v,x);
    }
}
ll lca(ll x,ll y){
    if(dep[x]<dep[y]) swap(x,y);
    for(ll i = 20; i>=0; i--) if(dep[fa[x][i]]>=dep[y]) x = fa[x][i];
    if(x==y) return x;
    for(ll i = 20; i>=0; i--) if(fa[x][i]!=fa[y][i]) x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}
ll dis(ll x,ll y){
    ll LCA = lca(x,y);
    return dep[x]+dep[y]-dep[LCA]-dep[fa[LCA][0]];
}
ll Dis(ll x,ll y){
    ll LCA = lca(x,y);
    return dep[x]+dep[y]-2*dep[LCA];
}
ll cpr(ll x,ll y){
    for(ll i = 0; i<min(son[x].size(), son[y].size()); i++){
        ll X = son[x][i], Y = son[y][i], tmp = cpr(X,Y);
        if(tmp!=-1) return tmp;
    }
    if(son[x].size()>son[y].size()) return 1;
    else if(son[x].size()<son[y].size()) return 0;
    return -1;
}
bool cmp(ll a,ll b){
    ll tmp = cpr(a,b);
    if(tmp==-1) tmp = 1;
    return tmp;
}
void dfs2(ll x,ll f){
    for(ll i = 0; i<e[x].size(); i++){
        ll v = e[x][i];
        if(v==f) continue;
        dfs2(v,x); son[x].push_back(v);
    }
    sort(son[x].begin(), son[x].end(), cmp);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>id>>n;
    for(ll i = 1; i<n; i++){
        ll x,y; cin>>x>>y; in[x]++, in[y]++;
        e[x].push_back(y), e[y].push_back(x);
    }
    cin>>m;
    if(id==1){
        for(ll i = 1; i<=n; i++) if(in[i]==n-1) root = i;
        for(ll i = 1; i<=m; i++){
            ll s,t,ox,oy,r; ans = 0;
            cin>>s>>t>>ox>>oy>>r;
            mp.clear();
            if(ox==0 && oy==0) solve(s,t,r);
            else if(ox==1 && oy==0){
                solve(s,t,r);
                solve(root,t,r);
                solve(t,t,r);
            } else if(ox==0 && oy==1){
                solve(s,t,r);
                solve(s,root,r);
                solve(s,s,r);
            } else{
                solve(s,t,r);
                solve(s,root,r);
                solve(s,s,r);
                solve(root,t,r);
                solve(root,s,r);
                solve(root,root,r);
                solve(t,s,r);
                solve(t,root,r);
                solve(t,t,r);
            }
            cout<<ans<<"\n";
        }
    } else if(id==2){
        dfs(1,0);
        for(ll i = 1; i<=m; i++){
            ll s,t,ox,oy,r; ans = 0;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0 && oy==0) ans = (s==t);
            else if(ox+oy==1) ans = 1;
            else ans = dis(s,t);
            cout<<ans<<"\n";
        }
    } else{
        dfs(1,0);
        for(ll i = 1; i<=m; i++){
            ll s,t,ox,oy,r; ans = 0;
            cin>>s>>t>>ox>>oy>>r;
            for(ll j = 1; j<=n; j++) son[j].clear();
            if(ox==0){
                dfs2(s,0);
                if(oy==0){
                    ll res = 0;
                    for(ll j = 1; j<=n; j++) {
                         if(cpr(j,t)==1) res++;
                    }
                    if(res+1<=r) ans++;
                } else{
                    for(ll T = 1; T<=n; T++){
                        if(Dis(T,s)+Dis(T,t)==Dis(s,t)){
                            ll res = 0;
                            for(ll j = 1; j<=n; j++) {
                                 if(cpr(j,T)==1) res++;
                            }
                            if(res+1<=r) ans++;
                        }
                    }
                }
            } else{
                if(oy==0){
                    for(ll S = 1; S<=n; S++){
                        if(Dis(S,s)+Dis(S,t)==Dis(s,t)){
                            for(ll j = 1; j<=n; j++) son[j].clear();
                            dfs2(S,0);
                            ll res = 0;
                            for(ll j = 1; j<=n; j++) {
                                 if(cpr(j,t)==1) res++;
                            }
                            if(res+1<=r) ans++;
                        }
                    }
                } else{
                    for(ll S = 1; S<=n; S++){
                        if(Dis(S,s)+Dis(S,t)==Dis(s,t)){
                            for(ll j = 1; j<=n; j++) son[j].clear();
                            dfs2(S,0);
                            for(ll T = 1; T<=n; T++){
                                if(Dis(T,s)+Dis(T,t)==Dis(s,t)){
                                    ll res = 0;
                                    for(ll j = 1; j<=n; j++) {
                                         if(cpr(j,T)==1) res++;
                                    }
                                    if(res+1<=r) ans++;
                                }
                            }
                        }
                    }
                }
            }
            cout<<ans<<"\n";
        }
    }
    return 0;
}
