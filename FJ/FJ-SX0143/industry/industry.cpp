#include<bits/stdc++.h>
#define re register
#define ll long long
#define ull unsigned ll
using namespace std;
inline ll read(){
    ll sum=0,f=1; char c=getchar();
    for(;c<'0'||'9'<c;c=getchar()) if(c=='-') f=-f;
    for(;'0'<=c&&c<='9';c=getchar()) sum=(sum<<1)+(sum<<3)+(c-'0');
    return sum*f;
}
int c_;
namespace sub1{
    const int N=1e5+10;
    int n,m,d[N],rt;
    vector<int> e[N];
    inline void mian(){
        n=read();
        for(re int i=1;i<n;i++){
            int u,v;
            u=read();v=read();
            e[u].push_back(v);
            e[v].push_back(u);
            d[u]++,d[v]++;
        }
        for(re int i=1;i<=n;i++)
            if(d[i]!=1) rt=i;
        m=read();
        while(m--){
            int s,t,ox,oy,r;
            s=read();t=read();ox=read();oy=read();r=read();
            if(ox==0&&oy==0){
                if(s==rt&&t==rt) printf("1\n");
                else if(s==rt||t==rt){
                    if(r>=2) printf("1\n");
                    else printf("0\n");
                }
                else if(s!=t){
                    if(r>=3) printf("1\n");
                    else printf("0\n");
                }
                else printf("1\n");
            }
            else if(ox==0||oy==0){
                if(s==rt&&t==rt) printf("1\n");
                else if(s==rt||t==rt) printf("%d\n",min(r,2));
                else if(s!=t) printf("%d\n",min(r,3));
                else printf("%d\n",1);
            }
            else{
                if(s==rt&&t==rt) printf("1\n");
                else if(s==rt||t==rt){
                    if(r==1) printf("2\n");
                    else printf("4\n");
                }
                else if(s!=t){
                    if(r==1) printf("3\n");
                    else if(r==2) printf("7\n");
                    else printf("9\n");
                }
                else printf("%d\n",1);
            }
        }
    }
}
namespace sub2{
    const int N=1e5+10;
    int n,m,d[N],st[20][N];
    vector<int> e[N];
    inline void dfs(re int u,re int fa){
        st[0][u]=fa,d[u]=d[fa]+1;
        for(re int i=1;i<19;i++) st[i][u]=st[i-1][st[i-1][u]];
        for(auto v:e[u]) if(v!=fa) dfs(v,u);
    }
    inline int lca(re int u,re int v){
        if(d[u]<d[v]) swap(u,v);
        for(re int i=19;i>=0;i--)
            if(d[st[i][u]]>=d[v]) u=st[i][u];
        if(u==v) return u;
        for(re int i=19;i>=0;i--){
            int tx=st[i][u];
            int ty=st[i][v];
            if(tx!=ty) u=tx,v=ty;
        }
        return st[0][u];
    }
    inline int dis(re int u,re int v){
        int z=lca(u,v);
        return d[u]+d[v]-2*d[z]+1;
    }
    inline void mian(){
        n=read();
        for(re int i=1;i<n;i++){
            int u,v;
            u=read();v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0); m=read();
        while(m--){
            int s,t,ox,oy,r;
            s=read();t=read();ox=read();oy=read();r=read();
            if(ox==0||oy==0) printf("1\n");
            else printf("%d\n",dis(s,t));
        }
    }
}
namespace sub3{
    namespace RND{
        ull R=230406;
        inline ull rnd(){
            R^=(R<<13); R^=(R>>7); R^=(R<<17);
            return R;
        }
    }
    const int N=2010;
    int n,m,a[N][N],h[N]; ull w[N];
    vector<int> e[N],p[N];
    vector<ull> hsh[N];
    inline void dfs(re int u,re int fa){
        for(auto v:e[u]){
            if(v==fa) continue;
            dfs(v,u); h[u]=max(h[u],h[v]+1);
        }
        p[h[u]].push_back(u);
    }
    inline bool work(re int I,re int x,re int y){
        int Lx=hsh[x].size(),Ly=hsh[y].size();
        int L=0,R=min(Lx,Ly)-1,z=-1;
        while(L<=R){
            int mid=L+R>>1;
            if(hsh[x][mid]!=hsh[y][mid]) R=mid-1;
            else L=mid+1,z=mid;
        }
        if(z==min(Lx,Ly)-1) return Lx<Ly;
        return a[I][e[x][z+1]]<a[I][e[y][z+1]];
    }
    inline void mian(){
        n=read();
        for(re int i=1;i<n;i++){
            int u,v;
            u=read();v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        for(re int i=0;i<=n;i++) w[i]=RND::rnd();
        for(re int i=1;i<=n;i++)
            sort(e[i].begin(),e[i].end());
        for(re int i=1;i<=n;i++){
            for(re int j=1;j<=n;j++) p[j].clear();
            for(re int j=1;j<=n;j++) h[j]=1;
            for(re int j=1;j<=n;j++) a[i][j]=0;
            dfs(i,0); int rk=n;
            for(re int j=1,L=1,R=0;j<=n;j++,L=R+1){
                R=L+p[j].size()-1;
                for(auto u:p[j]){
                    sort(e[u].begin(),e[u].end(),
                        [i](re int x,re int y){
                            return a[i][x]<a[i][y];
                        }
                    );
                    int M_=e[u].size();
                    hsh[u].resize(M_);
                    hsh[u][0]=w[a[i][e[u][0]]];
                    for(re int k=1;k<M_;k++)
                        hsh[u][k]=hsh[u][k-1]+(w[a[i][e[u][0]]]*i);
                }
                sort(p[j].begin(),p[j].end(),
                    [i](re int x,re int y){return work(i,x,y);}
                );
                for(auto x:p[j]){a[i][x]=rk; rk--;}
                for(re int k=p[j].size()-2;k>=0;k--){
                    if(!work(i,p[j][k],p[j][k+1]))
                        a[i][p[j][k]]=a[i][p[j][k+1]];
                }
            }
            // for(re int j=1;j<=n;j++) printf(">> rt = %d u = %d : rk = %d\n",i,j,a[i][j]);
        }
        m=read();
        while(m--){
            int s,t,ox,oy,r;
            s=read();t=read();ox=read();oy=read();r=read();
            if(a[s][t]<=r) printf("1\n");
            else printf("0\n");
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c_=read();
    if(c_==1) sub1::mian();
    else if(c_==2) sub2::mian();
    else sub3::mian();
    return 0;
}