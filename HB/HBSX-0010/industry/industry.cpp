#include<bits/stdc++.h>
using namespace std;
namespace baoli{
    const int N=3005;
    int n,q,ans[N<<4];
    vector<int> f[N];
    struct ask{
        int t,r,id;
    };
    vector<ask> g[N];

    vector<int> son[N];
    int tag[N];
    int cmp2(int x,int y){
        if(tag[x]==1&&tag[y]!=1) return -1;
        if(tag[x]!=1&&tag[y]==1) return 1;
        if(tag[x]==1&&tag[y]==1) return 0;
        int len=min(son[x].size(),son[y].size());
        for(int i=0;i<len;++i) {
            int now=cmp2(son[x][i],son[y][i]);
            if(now!=0) return now;
        }
        if(son[x].size()==son[y].size()) return 0;
        return son[x].size()>son[y].size()?1:-1;
    }
    bool cmp(int x,int y){
        if(tag[x]==1&&tag[y]!=1) return 0;
        if(tag[x]!=1&&tag[y]==1) return 1;
        if(tag[x]==1&&tag[y]==1) return x<y;
        int len=min(son[x].size(),son[y].size());
        for(int i=0;i<len;++i) {
            int now=cmp2(son[x][i],son[y][i]);
            if(now!=0) return now==-1?0:1;
        }
        if(son[x].size()==son[y].size()) return x<y;
        return son[x].size()>son[y].size();
    }
    void dfs(int x,int y){
        for(int u:f[x]) {
            if(u==y) continue;
            son[x].push_back(u); dfs(u,x);
        }
        if(son[x].empty()) tag[x]=1;
        sort(son[x].begin(),son[x].end(),cmp);
    }
    int a[N],rnk[N];
    void work(int rt){
        for(int i=1;i<=n;++i) son[i].clear(),tag[i]=0;
        dfs(rt,0);
        iota(a+1,a+n+1,1);
        sort(a+1,a+n+1,cmp);
        int now=0;
        for(int i=1;i<=n;++i) {
            if(i==1||cmp2(a[i],a[i-1])!=0) now=i;
            rnk[a[i]]=now;
        }
        for(auto e:g[rt]){
            if(rnk[e.t]<=e.r) ans[e.id]=1;
            else ans[e.id]=0;
        }
    }
    void solve(){
        cin>>n;
        for(int x,y,i=1;i<n;++i) {
            cin>>x>>y;
            f[x].push_back(y);
            f[y].push_back(x);
        }
        cin>>q;
        for(int s,t,x,y,r,i=1;i<=q;++i) {
            cin>>s>>t>>x>>y>>r;
            g[s].push_back({t,r,i});
        }
        for(int i=1;i<=n;++i) work(i);
        for(int i=1;i<=q;++i) cout<<ans[i]<<'\n';
    }
}
namespace juhua{
    const int N=1e5+6;
    int n,q,deg[N];
    void solve(){
        cin>>n;
        for(int x,y,i=1;i<n;++i) cin>>x>>y,deg[x]++,deg[y]++;

        int c=0;
        for(int i=1;i<=n;++i) if(deg[i]==n-1) c=i;

        cin>>q;
        for(int s,t,ox,oy,r,i=1;i<=q;++i) {
            cin>>s>>t>>ox>>oy>>r;
            vector<int> sx,sy;
            if(ox==0) sx.push_back(s);
            else if(s==t) sx.push_back(s);
            else if(s==c||t==c) sx.push_back(s),sx.push_back(t);
            else sx.push_back(s),sx.push_back(t),sx.push_back(c);

            if(oy==0) sy.push_back(t);
            else if(s==t) sy.push_back(t);
            else if(s==c||t==c) sy.push_back(s),sy.push_back(t);
            else sy.push_back(s),sy.push_back(t),sy.push_back(c);

            int ans=0;
            for(int x:sx) for(int y:sy) {
                if(x==c) {
                    if(y==c) ans+=(r>=1);
                    else ans+=(r>=2);
                }
                else {
                    if(y==x) ans+=(r>=1);
                    else if(y==c) ans+=(r>=2);
                    else ans+=(r>=3);
                }
            }
            cout<<ans<<'\n';
        }
    }
}
namespace m1{
    const int N=1e5+6;
    int n,q;
    vector<int> f[N];
    int fa[N],siz[N],dep[N],top[N],son[N],mxdep=0;
    void dfs(int x,int y){
        dep[x]=dep[y]+1; fa[x]=y; siz[x]=1; mxdep=max(mxdep,dep[x]);
        for(int u:f[x]) {
            if(u==y) continue;
            dfs(u,x); siz[x]+=siz[u]; 
            if(siz[u]>siz[son[x]]) son[x]=u;
        }
    }
    void dfs2(int x,int y){
        top[x]=y;
        if(!son[x]) return;
        dfs2(son[x],y);
        for(int u:f[x]) if(!top[u]) dfs2(u,u);
    }
    int lca(int x,int y){
        while(top[x]!=top[y]) {
            if(dep[top[x]]>dep[top[y]]) x=fa[top[x]];
            else y=fa[top[y]];
        }
        return dep[x]<dep[y]?x:y;
    }
    void solve(){
        cin>>n;
        for(int x,y,i=1;i<n;++i) {
            cin>>x>>y;
            f[x].push_back(y);
            f[y].push_back(x);
        }
        dfs(1,0); dfs2(1,1);
        cin>>q;
        for(int s,t,ox,oy,r,i=1;i<=q;++i) {
            cin>>s>>t>>ox>>oy>>r;
            if(ox+oy==0) cout<<(s==t?1:0)<<'\n';
            if(ox+oy==1) cout<<1<<'\n';
            if(ox+oy==2) {
                cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
            }
        }
    }
}
namespace m2{
    const int N=1e5+6;
    int n,q,siz[N],fa[N],lim[N];
    vector<int> f[N];
    void dfs(int x,int y){
        siz[x]=1; fa[x]=y;
        for(int u:f[x]){
            if(u==y) continue;
            dfs(u,x);
            lim[x]=max(lim[x],lim[u]+1);
        }
    }
    void solve(){
        cin>>n;
        for(int x,y,i=1;i<n;++i) {
            cin>>x>>y;
            f[x].push_back(y);
            f[y].push_back(x);
        }
        dfs(1,0); 
        cin>>q;
        for(int s,t,ox,oy,r,i=1;i<=q;++i) {
            cin>>s>>t>>ox>>oy>>r;
            
            if(s==t) cout<<1<<'\n';
            else {
                int mx=0,flag=0;
                for(int u:f[s]) {
                    if(u==t) flag=1;
                    if(u!=fa[s]) mx=max(mx,lim[u]);
                }
                if(flag==0) {cout<<0<<'\n'; continue;}
                if(s!=1) mx=max(mx,lim[fa[s]]);
                if(fa[s]==t) {
                    if(mx==lim[t]) cout<<1<<'\n';
                    else cout<<0<<'\n';
                } 
                else {
                    if(mx==lim[t]) cout<<1<<'\n';
                    else cout<<0<<'\n';
                }
            }
        }

    }

}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int id; cin>>id;
    if(id==1) juhua::solve();
    if(id==2) m1::solve();
    if(3<=id&&id<=4) m2::solve();
    if(5<=id&&id<=8) baoli::solve();
	return 0;
}