#include <bits/stdc++.h>
using namespace std;
#define N 100010
int fa[N],dis[N],d[N],root,mx[N],rnk[N];
vector <int> vc[N],id[N];
vector <int> path_random(int x,int y){
    vector <int> ans;
    if (dis[x]<dis[y]) swap(x,y);
    while (dis[x]!=dis[y]){
        ans.push_back(x); x=fa[x];
    }
    while (x!=y){
        ans.push_back(x); ans.push_back(y);
        x=fa[x]; y=fa[y];
    }
    ans.push_back(x);
    return ans;
}
int rnk_flower(int x,int y){
    if (x==y) return 1;
    if (x==root) return 2;
    if (y==root) return 2;
    return 3;
}
void dfs(int id,int f){
    dis[id]=dis[f]+1; fa[id]=f; mx[id]=0;
    for (auto x:vc[id]){
        if (x==f)continue;
        dfs(x,id); mx[id]=max(mx[id],mx[x]+1);
    }
}
multiset <int> mem[N];
bool cmp(int a,int b){
    return mem[a]<mem[b];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int c,n; cin>>c>>n;
    if (c==1){
        for (int i=1; i<n; i++){
            int u,v; cin>>u>>v;
            vc[u].push_back(v);
            vc[v].push_back(u);
            d[u]++; d[v]++;
        }
        for (int i=1; i<=n; i++){
            if (d[i]==n-1) root=i;
        }
        dfs(root,0);
        int m; cin>>m;
        for (int i=1; i<=m; i++){
            int s,t,a,b,c; cin>>s>>t>>a>>b>>c;
            vector <int> x=path_random(s,(a?t:s));
            vector <int> y=path_random(t,(b?s:t));
            int ans=0;
            for (auto u:x)for(auto v:y){
                if (rnk_flower(u,v)<=c) ans++;
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
    if (c==2){
        for (int i=1; i<n; i++){
            int u,v; cin>>u>>v;
            vc[u].push_back(v);
            vc[v].push_back(u);
        }
        root=1; dfs(root,0);
        int m; cin>>m;
        for (int i=1; i<=m; i++){
            int s,t,a,b,c; cin>>s>>t>>a>>b>>c;
            vector <int> x=path_random(s,(a?t:s));
            vector <int> y=path_random(t,(b?s:t));
            int ans=0;
            sort(x.begin(),x.end()); sort(y.begin(),y.end());
            while (x.size()&&y.size()){
                if (x.back()==y.back()) ans++,x.pop_back(),y.pop_back();
                else if (x.back()>y.back()) x.pop_back();
                else y.pop_back();
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
    if (c<=8){
        for (int i=1; i<n; i++){
            int u,v; cin>>u>>v;
            vc[u].push_back(v);
            vc[v].push_back(u);
        }
        int m; cin>>m;
        for (int i=1; i<=m; i++){
            int s,t,a,b,c; cin>>s>>t>>a>>b>>c;
            dfs(s,0);
            for (int j=0; j<n; j++){
                id[j].clear();
            }
            for (int j=1; j<=n; j++){
                id[mx[j]].push_back(j);
            }
            int tot=0;
            for (int j=0; j<n; j++){
                for (auto x:id[j]){
                    mem[x].clear();
                    for (auto y:vc[x]){
                        if (y!=fa[x]) mem[x].insert(-rnk[y]);
                    }
                }
                sort(id[j].begin(),id[j].end(),cmp);
                reverse(id[j].begin(),id[j].end());
                for (int k=0; k<id[j].size(); k++){
                    if (k==0||cmp(id[j][k-1],id[j][k])) tot++;
                    rnk[id[j][k]]=tot;
                }

            }
            int ans=1;
            for (int i=1; i<=n; i++){
                if (mx[i]==mx[t]&&mem[i]>mem[t]||mx[i]>mx[t]) ans++;
            }
            cout<<(ans<=c?1:0)<<"\n";
        }
    }
}
