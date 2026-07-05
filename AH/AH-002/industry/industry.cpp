#include<bits/stdc++.h>
using namespace std;
template<typename T>void in(T &x){
    int f=1;char c=getchar();
    while((c<'0'||c>'9')&&c!='-') c=getchar();
    if(c=='-'){c=getchar();f=-1;}
    for(x=0;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
    x*=f;
}
const int N=1e5+5;
int cid,n,q,d[N];
struct edges{int to,next;}edge[2*N];int head[N],kk;
void insert(int a,int b){edge[++kk]=(edges){b,head[a]},head[a]=kk;}
int dep[N],anc[N][20];
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int j=19;j>=0;j--) if(dep[anc[x][j]]>=dep[y]) x=anc[x][j];
    if(x==y) return x;
    for(int j=19;j>=0;j--) if(anc[x][j]^anc[y][j]) x=anc[x][j],y=anc[y][j];
    return anc[x][0];
}
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    anc[u][0]=fa;for(int i=1;i<=19;++i) anc[u][i]=anc[anc[u][i-1]][i-1];
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;if(v==fa) continue;
        dfs(v,u);
    }
}
namespace sub1{
    int id;
    vector<int> get(int x,int y){
        if(x==y) return vector<int>{x};
        if(x!=id&&y!=id) return vector<int>{x,id,y};
        else return vector<int>{x,y};
    }
    void wk(){
        for(int i=1;i<=n;++i) if(d[i]>d[id]) id=i;
        for(int i=1;i<=q;++i){
            int x,y,o,oo,r,ans=0;
            in(x),in(y),in(o),in(oo),in(r);       
            vector<int> a,b;
            a=o?get(x,y):vector<int>{x};
            b=oo?get(x,y):vector<int>{y};
            for(int u:a) for(int v:b){
                if(u==v){ans++;continue;}
                if(v==id) ans+=r>=2;
                else if(u==id) ans+=r>=2;
                else ans+=r>=3;
            }
            printf("%d\n",ans);
        }
    }
}
namespace sub2{
    void wk(){
        for(int i=1;i<=q;++i){
            int x,y,o,oo,r,ans=0;
            in(x),in(y),in(o),in(oo),in(r);
            if(!o&&!oo) ans=(x==y);
            else if(o&&oo) ans=dep[x]+dep[y]-2*dep[lca(x,y)]+1;
            else ans=1;
            printf("%d\n",ans);
        }
    }
}
vector<int> rk[N];
int dcmp(int x,int y){
    int l1=rk[x].size(),l2=rk[y].size();
    for(int i=1;;++i){
        if(i==l1&&i==l2) return 0;
        if(i==l1) return -1;
        if(i==l2) return 1;
        int res=dcmp(rk[x][i],rk[y][i]);
        if(res!=0) return res;
    }
    return 0;
}
bool cmp(int x,int y){
    int res=dcmp(x,y);
    return res==0?x<y:(res==-1?0:1);
}
void dfs1(int u,int fa){
    rk[u].clear();
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;if(v==fa) continue;
        dfs1(v,u);
        vector<int> tmp(rk[u].size()+rk[v].size());
        merge(rk[u].begin(),rk[u].end(),rk[v].begin(),rk[v].end(),tmp.begin(),cmp);
        swap(rk[u],tmp);
    }
    rk[u].insert(rk[u].begin(),u);
    // printf("%d\n",u);
    // for(int v:rk[u]) printf("%d ",v);
    // printf("\n");
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    in(cid),in(n);
    for(int i=1,x,y;i<n;++i){
        in(x),in(y);
        insert(x,y),insert(y,x);
        d[x]++,d[y]++;
    }
    dfs(1,0);
    in(q);
    if(cid==1){sub1::wk();return 0;}
    if(cid==2){sub2::wk();return 0;}
    for(int i=1;i<=q;++i){
        int x,y,o,oo,r,ans=0,now=1;
        in(x),in(y),in(o),in(oo),in(r);
        dfs1(x,0);
        for(int l=rk[x].size(),i=0;i<l;++i){
            if(rk[x][i]==y) break;
            now+=dcmp(rk[x][i],y);
        }
        printf("%d\n",now<=r);
    }
    return 0;
}