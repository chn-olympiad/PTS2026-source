#include <bits/stdc++.h>
using namespace std;
int c,n,m,s,t,ox,oy,r,root,d[100005],fa[100005][20],vis[100005],f,ans;
vector<int> a[100005];
vector<int> v1,v2;
void dg(int x){
    for(int i=0;i<a[x].size();i++){
        int y=a[x][i];
        if(y==fa[x][0]) continue;
        d[y]=d[x]+1;
        fa[y][0]=x;
        dg(y);
    }
}
void d1(int x,int y){
    if(d[x]<d[y]) swap(x,y);
    while(d[x]>d[y]){
        v1.push_back(x);
        x=fa[x][0];
    }
    while(x!=y){
        v1.push_back(x);
        v1.push_back(y);
        x=fa[x][0];y=fa[y][0];
    }
    v1.push_back(x);
}
void d2(int x,int y){
    if(d[x]<d[y]) swap(x,y);
    while(d[x]>d[y]){
        v2.push_back(x);
        x=fa[x][0];
    }
    while(x!=y){
        v2.push_back(x);
        v2.push_back(y);
        x=fa[x][0];y=fa[y][0];
    }
    v2.push_back(x);
}
int lca(int x,int y){
    if(d[x]<d[y]) swap(x,y);
    for(int i=19;i>=0;i--){
        if(d[fa[x][i]]>=d[y]) x=fa[x][i];
    }
    if(x==y) return x;
    for(int i=19;i>=0;i--){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    return fa[x][0];
}
int main(){
    ios_base::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        a[x].push_back(y);
        a[y].push_back(x);
    }
    for(int j=1;j<=n;j++){
        if(a[j].size()==n-1) root=j;
    }
    d[1]=1;
    dg(1);
    for(int i=1;i<20;i++){
        for(int j=1;j<=n;j++){
            fa[j][i]=fa[fa[j][i-1]][i-1];
        }
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        v1.clear();v2.clear();
        if(ox==0) v1.push_back(s);
        else d1(s,t);
        if(oy==0) v2.push_back(t);
        else d2(s,t);
        ans=0;
        if(c==1){
            for(int j=0;j<v1.size();j++){
                for(int k=0;k<v2.size();k++){
                    if(v1[j]==v2[k]) f=1;
                    else if(v1[j]==root||v2[k]==root) f=2;
                    else f=3;
                    if(f<=r) ans++;
                }
            }
        }
        else if(c==2){
            if(ox==0&&oy==0) ans=(s==t);
            else if(ox==1&&oy==1) ans=d[s]+d[t]-2*d[lca(s,t)]+1;
            else ans=1;
        }
        cout<<ans<<"\n";
    }
    return 0;
}
