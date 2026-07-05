#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
#define ll long long
int c,n,m,rt,lg2[N],fa[N][18],dep[N];
vector<int> v[N];
int f(int x,int y){
    if(x==rt){
        if(y==rt) return 1;
        return 2;
    }
    if(y==x) return 1;
    if(y==rt) return 2;
    return 3;
}
void dfs(int x){
    dep[x]=dep[fa[x][0]]+1;
    for(int i=1;i<=lg2[dep[x]];i++) fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int y:v[x]){
        if(y==fa[x][0]) continue;
        fa[y][0]=x; dfs(y);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) x=fa[x][lg2[dep[x]-dep[y]]];
    if(x==y) return x;
    for(int i=lg2[dep[x]];i>=0;i--)
        if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int x,y; cin>>x>>y;
        v[x].push_back(y),v[y].push_back(x);
    }
    lg2[1]=0;
    for(int i=2;i<=n;i++) lg2[i]=lg2[i>>1]+1;
    dfs(1);
    for(int i=1;i<=n;i++){
        if((int)v[i].size()==n-1){
            rt=i;
            break;
        }
    }
    cin>>m;
    while(m--){
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        int ans=0;
        if(c==1){
            vector<int> vx,vy;
            vx.push_back(s);
            if(ox&&s!=t){
                vx.push_back(t);
                if(s!=rt&&t!=rt) vx.push_back(rt);
            }
            vy.push_back(t);
            if(oy&&s!=t){
                vy.push_back(s);
                if(s!=rt&&t!=rt) vy.push_back(rt);
            }
            for(int i:vx) for(int j:vy) ans+=(f(i,j)<=r);
        }
        else{
            if(ox&&oy) ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            else if((!ox)&&(!oy)&&s!=t) ans=0;
            else ans=1;
        }
        cout<<ans<<"\n";
    }
    return 0;
}