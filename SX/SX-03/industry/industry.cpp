#include <bits/stdc++.h>

#define endl "\n"
#define ll long long
#define i128 __int128
#define vei vector<int>
#define pii pair<int,int>
#define pq priority_queue
#define pb push_back
#define fi first
#define se second
#define ub upper_bound
#define lb lower_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;


namespace Sub1{
    const int N=1e5+5;
    int n,m,rt;
    bool vis[N];
    vector <int> ve[N];
    int ask(int s,int t,int r){
        if(s==rt){
            if(t==rt) return 1;
            else return r>1;
        }
        else{
            if(t==s) return 1;
            else if(t==rt) return r>1;
            else return r>2;
        }
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ve[u].pb(v);
            ve[v].pb(u);
            if(vis[u]) rt=u;
            if(vis[v]) rt=v;
            vis[u]=1,vis[v]=1;
        }
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,x,y,r,ans=0;
            cin>>s>>t>>x>>y>>r;
            vector <int> xx,yy;
            if(x==0) xx.pb(s);
            else{
                if(s==t) xx.pb(s);
                else if(s==rt) xx.pb(rt),xx.pb(t);
                else{
                    if(t==rt) xx.pb(s),xx.pb(rt);
                    else xx.pb(s),xx.pb(rt),xx.pb(t);
                }
            }
            if(y==0) yy.pb(t);
            else{
                if(s==t) yy.pb(s);
                else if(s==rt) yy.pb(rt),yy.pb(t);
                else{
                    if(t==rt) yy.pb(s),yy.pb(rt);
                    else yy.pb(s),yy.pb(rt),yy.pb(t);
                }
            }
            for(auto ss:xx) for(auto tt:yy) ans+=ask(ss,tt,r);
            cout<<ans<<endl;
        }
    }
}
namespace Sub2{
    const int N=1e5+5,L=18;
    int n,m,dep[N],fa[N][L];
    vector <int> ve[N];
    void dfs(int u,int f){
        fa[u][0]=f,dep[u]=dep[f]+1;
        for(int i=1;i<L;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
        for(auto v:ve[u]){
            if(v==f) continue;
            dfs(v,u);
        }
    }
    int lca(int u,int v){
        if(dep[u]<dep[v]) swap(u,v);
        for(int i=L-1;i>=0;i--) if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
        if(u==v) return u;
        for(int i=L-1;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
        return fa[u][0];
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ve[u].pb(v);
            ve[v].pb(u);
        }
        dfs(1,0);
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,x,y,r;
            cin>>s>>t>>x>>y>>r;
            if(x==0){
                if(y==0){
                    if(s==t) cout<<1<<endl;
                    else cout<<0<<endl;
                }
                else{
                    cout<<1<<endl;
                }
            }
            else{
                if(y==0){
                    cout<<1<<endl;
                }
                else{
                    int l=lca(s,t);
                    cout<<dep[s]-dep[l]+dep[t]-dep[l]+1<<endl;
                }
            }
        }
    }
}
namespace Sub3{
    const int N=2005;
    int n,m,ans[N][N],cnt[N],fa[N],rk[N],rrk[N];
    vector <int> ve[N],a[N];
    void dfs(int u,int f){
        fa[u]=f;
        for(auto v:ve[u]){
            if(v==f) continue;
            dfs(v,u);
            cnt[u]++;
        }
    }
    void merge(int u,int v,int k){
        vector <int> res;
        res.pb(k);
        for(int x=0,y=0;x<a[u].size()||y<a[v].size();){
            if(x==a[u].size()) res.pb(a[v][y++]);
            else if(y==a[v].size()) res.pb(a[u][x++]);
            else{
                if(a[u][x]<a[v][y]) res.pb(a[v][y++]);
                else res.pb(a[u][x++]);
            }
        }
        a[u]=res;
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ve[u].pb(v);
            ve[v].pb(u);
        }
        for(int r=1;r<=n;r++){
            // cout<<r<<": "<<endl;
            for(int i=0;i<=n;i++) a[i].clear(),cnt[i]=0;
            dfs(r,0);
            pq <pair<vector<int>,int>,vector<pair<vector<int>,int> > ,greater<pair<vector<int>,int> > > q;
            for(int i=1;i<=n;i++) if(cnt[i]==0) q.push({a[i],i});
            int las=0,tot=0;
            while(!q.empty()){
                int u=q.top().se;
                // cout<<u<<"   ";
                q.pop();
                if(las!=0&&a[u]==a[las]) rk[u]=rk[las],tot++;
                else rk[u]=++tot,las=u;
                if(u==r) break;
                merge(fa[u],u,rk[u]);
                if(--cnt[fa[u]]==0) q.push({a[fa[u]],fa[u]});
            }
            // cout<<endl;
            for(int i=1;i<=n;i++) rrk[i]=rk[i];
            sort(rrk+1,rrk+n+1);
            for(int i=1;i<=n;i++){
                int k=ub(rrk+1,rrk+n+1,rk[i])-rrk;
                ans[r][i]=n+2-k;
            }
            // for(int i=1;i<=n;i++){
            //     cout<<i<<'('<<ans[r][i]<<"): ";
            //     for(auto v:a[i]) cout<<v<<" ";
            //     cout<<endl;
            // }
            // for(int i=1;i<=n;i++) cout<<"["<<(a[1]<a[i])<<"]";
            // cout<<endl;
        }
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,x,y,r;
            cin>>s>>t>>x>>y>>r;
            if(s==t) cout<<1<<endl;
            else cout<<(ans[s][t]<=r)<<endl;
        }
    }
}
signed main(){
    File("industry");
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    cin>>c;
    if(c==1) while(T--) Sub1::solve();
    else if(c==2) while(T--) Sub2::solve();
    else while(T--) Sub3::solve();
    return 0;
}
/*
ulimit -v 1024000
ulimit -s 1024000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow industry.cpp -o industry
./industry <industry11.in >industry11.out
./industry <industry12.in >industry12.out
time ./industry
diff -ZB industry.out industry.ans
*/