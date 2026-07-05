#include<bits/stdc++.h>
using namespace std;
int read();
struct node{
    int x,y,ox,oy,r;
}b[100010];
int c,n,m,q,f[100010][20],d[100010];
vector<int>a[100010];
int calca(int x,int y,int r,int rt){
    if(x==rt){
        if(y==rt&&r>=1||r>=2)return 1;
        return 0;
    }
    if(x==y&&r>=1||y==rt&&r>=2||r>=3)return 1;
    return 0;
}
void solvea(){
    int rt=0;
    for(int i=1;i<=n;i++){
        if(a[i].size()>a[rt].size()){
            rt=i;
        }
    }
    vector<int>xx,yy;
    for(int i=0;i<m;i++){
        xx.clear();yy.clear();
        xx.push_back(b[i].x);
        yy.push_back(b[i].y);
        if(b[i].x!=b[i].y){
            if(b[i].ox){
                if(b[i].x!=rt)xx.push_back(rt);
                if(b[i].y!=rt)xx.push_back(b[i].y);
            }
            if(b[i].oy){
                if(b[i].x!=rt)yy.push_back(b[i].x);
                if(b[i].y!=rt)yy.push_back(rt);
            }
        }
        int ans=0;
        for(int j=0;j<xx.size();j++){
            for(int k=0;k<yy.size();k++){
                ans+=calca(xx[j],yy[k],b[i].r,rt);
            }
        }
        cout<<ans<<endl;
    }
}
void dfsb(int x,int p){
    f[x][0]=p;
    d[x]=d[p]+1;
    for(int i=0;i<a[x].size();i++){
        if(a[x][i]==p)continue;
        dfsb(a[x][i],x);
    }
}
int lca(int x,int y){
    if(d[x]<d[y])swap(x,y);
    for(int i=19;i>=0;i--){
        if(d[f[x][i]]>=d[y]){
            x=f[x][i];
        }
    }
    if(x==y)return x;
    for(int i=19;i>=0;i--){
        if(f[x][i]!=f[y][i]){
            x=f[x][i];
            y=f[y][i];
        }
    }
    return f[x][0];
}
int dis(int x,int y){
    return d[x]+d[y]-2*d[lca(x,y)]+1;
}
void solveb(){
    dfsb(1,0);
    for(int i=1;i<20;i++){
        for(int j=1;j<=n;j++){
            f[j][i]=f[f[j][i-1]][i-1];
        }
    }
    for(int i=0;i<m;i++){
        if(b[i].ox&&b[i].oy){
            cout<<dis(b[i].x,b[i].y)<<endl;
        }
        else{
            cout<<1<<endl;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        a[u].push_back(v);
        a[v].push_back(u);
    }
    cin>>m;
    for(int i=0;i<m;i++){
        b[i].x=read();b[i].y=read();b[i].ox=read();b[i].oy=read();b[i].r=read();
    }
    if(c==1){
        solvea();
    }
    else{
        solveb();
    }
    return 0;
}
int read(){
    int ret=0,sg=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')sg=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        ret=ret*10+c-'0';
        c=getchar();
    }
    return ret*sg;
}
