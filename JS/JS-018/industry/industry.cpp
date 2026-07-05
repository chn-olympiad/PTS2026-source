#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N1=2005;
const int N2=100005;
int c,n;
vector <int> v[N2];
inline int solve(int s,int t,int root,int r) {
    if(s==root) {
        if(t==root) return 1;
        else if(r!=1) return 1;
        else return 0;
    }
    else {
        if(t==s) return 1;
        else if(t==root && r>=2) return 1;
        else if(r>=3) return 1;
        else return 0;
    }
}
vector <int> ret;
inline vector <int> byside(int s,int t,int root) {
    ret.clear();
    if(s==t) {
        ret.push_back(s);
        return ret;
    }
    else {
        if(s!=root) ret.push_back(s);
        if(t!=root) ret.push_back(t);
        ret.push_back(root);
        return ret;
    }
}
int dep[N2];
int fa[N2][19];
inline int lca(int x,int y) {
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=18;i>=0;--i)
        if((dep[x]-dep[y]) & (1 << i)) x=fa[x][i];
    for(int i=18;i>=0;--i)
        if(fa[x][i]!=fa[y][i]) {
            x=fa[x][i];
            y=fa[y][i];
        }
    if(x!=y) x=fa[x][0];
    return x;
}
inline int dist(int x,int y) {
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
inline void dfs(int x,int f) {
    fa[x][0]=f;
    dep[x]=dep[f]+1;
    for(int i=1;i<=18;++i)
        fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int i=0;i<v[x].size();++i)
        if(v[x][i]!=f) dfs(v[x][i],x);
}
int answer[N1];
vector <pair <int,pair <int,int> > > myqueries[N1];
int d[N1][N1];
vector <int> mysons[N1];
inline void dfs3(int st,int x,int f) {
    if(st!=x) mysons[st].push_back(x);
    for(int i=0;i<v[x].size();++i)
        if(v[x][i]!=f) dfs3(st,v[x][i],x);
}
inline void dfs2(int x,int f) {
    for(int i=0;i<v[x].size();++i)
        if(v[x][i]!=f) {
            dfs2(v[x][i],x);
            dfs3(x,x,f);
        }
}
inline int dp(int a,int b) {
    if(d[a][b]!=-1) return d[a][b];
    for(int i=0;i<mysons[a].size();++i)
        for(int j=i;j<mysons[a].size()-1;++j)
            if(dp(mysons[a][j],mysons[a][j+1])==1) swap(mysons[a][j],mysons[a][j+1]);
    for(int i=0;i<mysons[b].size();++i)
        for(int j=i;j<mysons[b].size()-1;++j)
            if(dp(mysons[b][j],mysons[b][j+1])==1) swap(mysons[b][j],mysons[b][j+1]);
    for(int i=0;i<min(mysons[a].size(),mysons[b].size());++i) {
        int u=dp(mysons[a][i],mysons[b][i]);
        if(u) {
            d[a][b]=u;
            return u;
        }
    }
    if(mysons[a].size()>mysons[b].size()) {
        d[a][b]=2;
        return 2;
    }
    else if(mysons[a].size()<mysons[b].size()) {
        d[a][b]=1;
        return 1;
    }
    d[a][b]=0;
    return 0;
}
inline void changeroot(int x,int f) {
    for(int i=0;i<myqueries[x].size();++i) {
        int p=myqueries[x][i].second.second;
        int stx=myqueries[x][i].first;
        int rr=myqueries[x][i].second.first;
        int sumbig=0;
        for(int j=1;j<=n;++j)
            if(dp(stx,j)==1) ++sumbig;
        if(sumbig<rr) answer[p]=1;
    }
    for(int i=0;i<v[x].size();++i)
        if(v[x][i]!=f) {
            for(int j=1;j<=n;++j)
                d[j][x]=d[x][j]=d[j][v[x][i]]=d[v[x][i]][j]=-1;
            vector <int> mynewson,hisnew;
            swap(mynewson,mysons[x]);
            swap(mysons[v[x][i]],hisnew);
            dfs3(x,x,v[x][i]);
            dfs3(v[x][i],v[x][i],0);
            changeroot(v[x][i],x);
            swap(mysons[x],mynewson);
            swap(mysons[v[x][i]],hisnew);
        }
}
signed main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    memset(d,-1,sizeof(d));
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> n;
    for(int i=1;i<n;++i) {
        int x,y; cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if(c==1) {
        vector <int> a1,a2;
        int root=0;
        for(int i=1;i<=n;++i)
            if(v[i].size()==n-1) root=i;
        int m; cin >> m;
        for(int i=1;i<=m;++i) {
            int s,t,ox,oy,r,ans=0;
            cin >> s >> t >> ox >> oy >> r;
            if(ox==0) a1=byside(s,s,root);
            if(ox==1) a1=byside(s,t,root);
            if(oy==0) a2=byside(t,t,root);
            if(oy==1) a2=byside(s,t,root);
            for(int i=0;i<a1.size();++i)
                for(int j=0;j<a2.size();++j)
                    ans+=solve(a1[i],a2[j],root,r);
            cout << ans << "\n";
        }
    }
    if(c==2) {
        dfs(1,0);
        int m; cin >> m;
        for(int i=1;i<=m;++i) {
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox+oy==0) cout << (s==t) << "\n";
            if(ox+oy==1) cout << "1\n";
            if(ox+oy==2) cout << dist(s,t) << "\n";
        }
    }
    if(c>=5 && c<=8) {
        dfs2(1,0);
        int m; cin >> m;
        for(int i=1;i<=m;++i) {
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            myqueries[s].push_back(make_pair(t,make_pair(r,i)));
        }
        changeroot(1,0);
        for(int i=1;i<=m;++i)
            cout << answer[i] << "\n";
    }
    return 0;
}