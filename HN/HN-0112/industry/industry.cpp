#include <bits/stdc++.h>
using namespace std;
const int N=2e5+5;

int cc,n,m,dis[N],lc[21][N];
vector<int> g[N];

void dfs(int u,int fa){
    lc[0][u]=fa;
    dis[u]=dis[fa]+1;
    for(auto v:g[u]){
        if(v==fa) continue;
        dfs(v,u);
    }
}

int lca(int x,int y){
    if(dis[x]>dis[y]) swap(x,y);
    for(int i=19;i>=0;i--){
        if(dis[lc[i][y]]>=dis[x]){
            y=lc[i][y];
        }
    }
    if(x==y) return x;
    for(int i=19;i>=0;i--){
        if(lc[i][y]!=lc[i][x]){
            x=lc[i][x];
            y=lc[i][y];
        }
    }
    return lc[0][x];
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>cc;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(cc==1){
        cin>>m;
        int p=0;
        for(int i=1;i<=n;i++){
            if(g[i].size()==n-1) p=i;
        }
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(s==t){
                cout<<"1\n";
            }else{
                if(t==p || s==p){
                    if(ox==1){
                        if(oy==1){
                            if(r==1) cout<<"2\n";
                            else cout<<"4\n";
                        }else{
                            if(r==1) cout<<"1\n";
                            else cout<<"2\n";
                        }
                    }else{
                        if(oy==1){
                            if(r==1) cout<<"1\n";
                            else cout<<"2\n";
                        }else{
                            if(r==1) cout<<"0\n";
                            else cout<<"1\n";
                        }
                    }
                }else{
                    if(ox==1){
                        if(oy==1){
                            if(r==1) cout<<"3\n";
                            else if(r==2) cout<<"7\n";
                            else cout<<"9\n";
                        }else{
                            if(r==1) cout<<"1\n";
                            else if(r==2) cout<<"2\n";
                            else cout<<"3\n";
                        }
                    }else{
                        if(oy==1){
                            if(r==1) cout<<"1\n";
                            else if(r==2) cout<<"2\n";
                            else cout<<"3\n";
                        }else{
                            if(r<=2) cout<<"0\n";
                            else cout<<"1\n";
                        }
                    }
                }
            }
        }
    }else if(cc==2){
        dfs(1,0);
        for(int i=1;i<=19;i++){
            for(int j=1;j<=n;j++){
                lc[i][j]=lc[i-1][lc[i-1][j]];
            }
        }
        cin>>m;
        int p=0;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(s==t){
                cout<<"1\n";
            }else{
                if(ox==0 || oy==0) cout<<"1\n";
                else cout<<dis[s]+dis[t]-2*dis[lca(s,t)]+1<<"\n";
            }
        }
    }



    return 0;
}
