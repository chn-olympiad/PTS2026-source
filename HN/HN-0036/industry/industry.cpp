#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,u,v,s,t,ox,oy,r,rt,num,mn,mi,ans,deg[N],dep[N],lg[N],fa[N][20];
vector<int> g[N],alx,aly;
int f(int x,int y){
    if(x==y)return 1;
    if(x==rt)return 2;
    if(y==rt)return 2;
    return 3;
}
void dfs(int x,int fx){
    dep[x]=dep[fx]+1,fa[x][0]=fx;
    for(int i=1;i<=lg[dep[x]];i++)fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int y:g[x])if(y!=fx)dfs(y,x);return;
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    while(dep[x]>dep[y])x=fa[x][lg[dep[x]-dep[y]]];
    if(x==y)return x;
    for(int i=lg[dep[x]];i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v,deg[u]++,deg[v]++;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c==1){
        for(int i=1;i<=n;i++)if(deg[i]==n-1)rt=i;
        cin>>m;
        while(m--){
            alx.clear(),aly.clear();
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0)alx.push_back(s);
            if(ox==1){
                if(s==t)alx.push_back(s);
                else{
                    if(s==rt||t==rt)alx.push_back(s),alx.push_back(t);
                    else alx.push_back(s),alx.push_back(t),alx.push_back(rt);
                }
            }
            if(oy==0)aly.push_back(t);
            if(oy==1){
                if(s==t)aly.push_back(s);
                else{
                    if(s==rt||t==rt)aly.push_back(s),aly.push_back(t);
                    else aly.push_back(s),aly.push_back(t),aly.push_back(rt);
                }
            }
            ans=0;
            for(int x:alx)for(int y:aly)if(f(x,y)<=r)ans++;
            cout<<ans<<"\n";
        }
        return 0;
    }
    for(int i=2;i<=n;i++)lg[i]=lg[i/2]+1;
    dfs(1,0);
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(s==t)cout<<"1\n";
        else{
            if(ox==0){
                if(oy==1)cout<<"1\n";
                else cout<<"0\n";
            }
            else{
                if(oy==0)cout<<"1\n";
                else cout<<dis(s,t)+1<<"\n";
            }
        }
            
    }
    return 0;
}