#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m;
namespace sub1{
    int cnt[N],root;
    vector<int> xx;
    vector<int> yy;
    void init(){
        memset(cnt,0,sizeof cnt);
    }
    int check(int x,int y,int r){
        if(y==root)swap(x,y);
        int st;
        if(r>=1){
            if(x==y)return 1;
        }
        if(r>=2){
            if(x==root)return 1;
        }
        if(r>=3){
            if(x!=root)return 1;
        }
        return 0;
    }
    void solve(){
        init();
        cin >> n;
        for(int i=1;i<n;i++){
            int x,y;
            cin >> x >> y;
            cnt[x]++,cnt[y]++;
            if(cnt[x]==n-1)root=x;
            if(cnt[y]==n-1)root=y;
        }
        cin >> m;
        while(m--){
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            xx.clear();yy.clear();
            if(ox==1){
                xx.push_back(s);
                if(s!=t)
                    xx.push_back(t);
                if(s!=root&&t!=root)xx.push_back(root);
            }else{
                xx.push_back(s);
            }
            if(oy==1){
                yy.push_back(s);
                if(s!=t)
                    yy.push_back(t);
                if(s!=root&&t!=root)yy.push_back(root);
            }else{
                yy.push_back(t);
            }
            int ans=0;
            for(auto x:xx)for(auto y:yy){ans+=(int)(check(x,y,r));}
            cout << ans << '\n';
        }
    }
}
namespace sub2{
    vector<int>nbr[N];
    int f[N][25],dep[N];
    void pre_lca(int cur,int fa){
        dep[cur]=dep[fa]+1;
        f[cur][0]=fa;
        for(int i=1;(1<<i)<=dep[cur];i++){
            f[cur][i]=f[f[cur][i-1]][i-1];
        }
        for(int nxt:nbr[cur]){
            if(nxt==fa)continue;
            pre_lca(nxt,cur);
        }
        return ;
    }
    int lca(int x,int y){
        if(dep[x]<dep[y])swap(x,y);
        for(int i=19;i>=0;i--){
            if(dep[f[x][i]]>=dep[y]){
                x=f[x][i];
                // cerr<<i<<' ' <<x<<'\n';
            }
        }
        if(x==y)return x;
        for(int i=19;i>=0;i--){
            if(f[x][i]!=f[y][i]){
                x=f[x][i];
                y=f[y][i];
                // cerr<<i<<'\n';
                // cerr<<x << ' ' << y << '\n';
            }
        }
        return f[y][0];
    }
    int getdis(int x,int y){
        return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
    }
    void solve(){
        cin >> n;
        for(int i=1;i<=n;i++)nbr[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin >> u >> v;
            nbr[u].push_back(v);
            nbr[v].push_back(u);
        }
        pre_lca(1,0);
        cin >> m;
        while(m--){
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox==0||oy==0){
                if(ox==0&&oy==0&&s!=t)cout << 0 << '\n';
                else cout << 1 << '\n';
            }else{
                cout << getdis(s,t) << '\n';
            }
        }
    }
}
namespace sub3{
    vector<int> nbr[2005];
    int siz[2005],sizz[2005];
    vector<int> ran[2005];
    void dfs(int cur,int fa){
        siz[cur]=1;
        sizz[cur]=1;
        for(auto nxt:nbr[cur]){
            if(nxt==fa)continue;
            dfs(nxt,cur);
            siz[cur]=max(siz[nxt]+1,siz[cur]);
            sizz[cur]+=sizz[nxt];
        }
        return ;
    }
    void solve(){
        cin >> n;
        for(int i=1;i<n;i++){
            int x,y;
            cin >> x >> y;
            nbr[y].push_back(x);
            nbr[x].push_back(y);
        }
        cin >> m;
        while(m--){
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            memset(siz,0,sizeof siz);
            dfs(s,0);
            for(int i=1;i<=n;i++)ran[i].clear();
            for(int i=1;i<=n;i++){
                ran[siz[i]].push_back(sizz[i]);
            }
            for(int i=1;i<=n;i++)sort(ran[i].begin(),ran[i].end());
            // cerr << t << '\n';
            int tt=0;
            for(int i=n;i>siz[t];i--){
                // cerr<<tt<<'\n';
                tt+=ran[i].size();
            }
            // for(int x:ran[siz[t]]){
            //     if(x<sizz[t])tt++;
            // }
            if(tt<r)cout << "1\n";
            else cout << "0\n";
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> c;
    if(c==1)sub1::solve();
    if(c==2)sub2::solve();
    if(c==5||c==6||c==7||c==8)sub3::solve();
    return 0;
}