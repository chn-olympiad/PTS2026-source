#include<bits/stdc++.h>
using namespace std;
const int Siz=1<<18;char buf[Siz],*p1=buf,*p2=buf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,Siz,stdin),p1==p2)?EOF:*p1++
int read(){
    int a=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') a=a*10+ch-'0',ch=getchar();
    return a;
}
const int N=1e5+10;
struct node{int to,ne;}e[N<<1];
int cnt,fi[N],n,m,d[N];
void add(int u,int v){e[++cnt]={v,fi[u]},fi[u]=cnt;}
namespace Sub1{
vector<int>g[N];int ge[2010][2010];bool vis[N];
void dfs(int u,int fa){
    for(int i=fi[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) dfs(v,u),g[u].push_back(v);
}
int calc(int u,int v){
    if(ge[u][v]!=2) return ge[u][v];
    if(g[u].size()==0&&g[v].size()==0) return ge[u][v]=ge[v][u]=0;
    if(!vis[u]) sort(g[u].begin(),g[u].end(),[](int i,int j){return calc(i,j)==1;}),vis[u]=1;
    if(!vis[v]) sort(g[v].begin(),g[v].end(),[](int i,int j){return calc(i,j)==1;}),vis[v]=1;
    for(int i=0;i<min(g[u].size(),g[v].size());i++){
        int s=calc(g[u][i],g[v][i]);if(s!=0){ge[u][v]=s,ge[v][u]=-s;return ge[u][v];}
    }if(g[u].size()==g[v].size()) return ge[u][v]=ge[v][u]=0;
    g[u].size()>g[v].size()?(ge[u][v]=1,ge[v][u]=-1):(ge[v][u]=1,ge[u][v]=-1);
    return ge[u][v];
}
int solve(int x,int y,int r){
    for(int i=1;i<=n;i++){
        g[i].clear();vis[i]=0;for(int j=1;j<=n;j++) ge[i][j]=2;
    }dfs(x,0);int ans=1;for(int i=1;i<=n;i++) if(i!=y) ans+=(calc(i,y)==1);
    return ans<=r;
}
int Main(){
    m=read();int x,y,r;while(m--)
        x=read(),y=read(),read(),read(),r=read(),printf("%d\n",solve(x,y,r));
    return 0;
}
}
namespace Sub2{
int fa[N][20],dep[N];
void dfs(int u,int f){
    dep[u]=dep[f]+1,fa[u][0]=f;
    for(int i=1;i<=__lg(dep[u])+1;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int i=fi[u],v;i;i=e[i].ne) if((v=e[i].to)!=f) dfs(v,u);
}
int lca(int x,int y){
    // printf("%d,%d",x,y);
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) x=fa[x][__lg(dep[x]-dep[y])];
    if(x==y) return x;
    for(int i=__lg(dep[x])+1;i>=0;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    // printf("->%d\n",fa[x][0]);
    return fa[x][0];
}
int Main(){
    dfs(1,0);m=read();while(m--){
        int x=read(),y=read(),o1=read(),o2=read(),r=read();
        // printf("%d %d %d %d\n",x,y,o1,o2);
        if(o1==0&&o2==0) printf("%d\n",x==y);
        else if(o1==1&&o2==1) printf("%d\n",dep[x]+dep[y]-2*dep[lca(x,y)]+1);
        else printf("1\n");
    }return 0;
}
}
namespace Sub3{
int rt;int X[4],Y[4],c1,c2;
int rk(int i,int j){
    if(i==rt) return i==j?1:2;return i==j?1:j==rt?2:3;
}
int Main(){
    for(int i=1;i<=n;i++) if(d[i]>1){rt=i;break;}
    m=read();while(m--){
        int x=read(),y=read(),o1=read(),o2=read(),r=read();
        c1=c2=0;if(x==y) X[c1=1]=Y[c2=1]=x;
        else{
            if(o1==0) X[c1=1]=x;if(o2==0) Y[c2=1]=y;
            if(o1==1){
                if(x!=rt&&y!=rt) X[1]=x,X[2]=y,X[c1=3]=rt;
                else X[1]=x,X[c1=2]=y;
            }
            if(o2==1){
                if(x!=rt&&y!=rt) Y[1]=x,Y[2]=y,Y[c2=3]=rt;
                else Y[1]=x,Y[c2=2]=y;
            }
        }
        int ans=0;for(int i=1;i<=c1;i++) for(int j=1;j<=c2;j++) ans+=(rk(X[i],Y[j])<=r);
        printf("%d\n",ans);
    }return 0;
}
}
signed main(){
    freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
    int c=read();n=read();for(int i=1,u,v;i<n;i++) u=read(),v=read(),add(u,v),add(v,u),d[u]++,d[v]++;
    if(5<=c&&c<=8) return Sub1::Main();
    if(c==2) return Sub2::Main();
    if(c==1) return Sub3::Main();
    return 0;
}