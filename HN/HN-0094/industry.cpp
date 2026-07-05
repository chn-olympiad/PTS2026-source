#include <bits/stdc++.h>
using namespace std;
vector<int> g[200005];
int lstx=0,lsty=0;
int fa[200005],dep[200005],dp[200005][21];
void dfs(int cur,int F){
    for(int i=0;i<g[cur].size();i++){
        int v=g[cur][i];
        if(v==F){
            continue;
        }
        fa[v]=cur;
        dep[v]=dep[cur]+1;
        dp[v][0]=cur;
        dfs(v,cur);
    }
}
int n;
int f(int x,int y,int r){
    int w=0;
    if(x==y){
        w=1;
    }else if(x==lstx){
        w=2;
    }else {
        if(y==lstx){
            w=2;
        }else{
            w=3;
        }
    }
    return (w<=r);
}
int LCA(int x,int y){
    if(x==y){
        return x;
    }
    if(dep[x]<dep[y]){
        swap(x,y);
    }
    int id=20;
    while(id>=0){
        if(dep[x]-dep[y]>=(1<<id)){
            x=dp[x][id];
        }
        id--;
    }
    if(x==y){
        return x;
    }
    id=20;
    while(id>=0){
        if(dp[x][id]!=dp[y][id]){
            x=dp[x][id];
            y=dp[y][id];
        }
        id--;
    }
    return dp[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        if(lstx==0 && lsty==0){
            lstx=x;
            lsty=y;
        }
        if(lstx!=x && lstx!=y){
            lstx=-1;
        }
        if(lsty!=x && lsty!=y){
            lsty=-1;
        }
        g[x].push_back(y);
        g[y].push_back(x);
    }
    if(lstx==-1){
        swap(lstx,lsty);
    }
    if(lstx!=-1){
        dfs(lstx,-1);
        int m;
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> vecX1,vecY1;
            if(ox==0){
                vecX1.push_back(s);
            }else{
                int S=s,T=t;
                while(S!=T){
                    if(dep[S]<dep[T]){
                        swap(S,T);
                    }
                    vecX1.push_back(S);
                    S=fa[S];
                }
                vecX1.push_back(S);
            }
            if(oy==0){
                vecY1.push_back(t);
            }else{
                int S=s,T=t;
                while(S!=T){
                    if(dep[S]<dep[T]){
                        swap(S,T);
                    }
                    vecY1.push_back(S);
                    S=fa[S];
                }
                vecY1.push_back(S);
            }
            int ans=0;
            for(int x:vecX1){
                for(int y:vecY1){
                    ans+=f(x,y,r);
                }
            }
            cout<<ans<<'\n';
        }
    }else {
        dfs(1,0);
        int m;
        cin>>m;
        for(int i=1;i<=20;i++){
            for(int j=1;j<=n;j++){
                dp[j][i]=dp[dp[j][i-1]][i-1];
            }
        }
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0 && oy==0){
                cout<<(s==t)<<'\n';
            }else if(ox==1 && oy==1){
                int LL=LCA(s,t);
                cout<<dep[s]+dep[t]-dep[LL]*2+1<<'\n';
            }else{
                cout<<1<<'\n';
            }
        }

    }
    
    return 0;
}