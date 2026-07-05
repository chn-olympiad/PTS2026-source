#include<bits/stdc++.h>
using namespace std;int read();
const int N=100005,K=20,M=2005;
int cid,n,rt,fa[N],dep[N],mxd[N],f[K][N];
vector<int> v[N],g[N],h[N];int rk[M][M];
void dfs(int t){
    mxd[t]=1;
    for(auto i:v[t]){
        if(fa[t]==i) continue;
        fa[i]=t,dep[i]=dep[t]+1;dfs(i);
        mxd[t]=max(mxd[t],mxd[i]+1);
    }
}
int solve(int t,int i,int hi){
    if(cid==1){
        if(t==rt){
            if(i==rt) return (hi>=1);
            else return (hi>=2);
        }else{
            if(i==t) return (hi>=1);
            else if(i==rt) return (hi>=2);
            else return (hi>=3);
        }
    }else if(cid==2){
        return (t==i);
    }else{
        return rk[t][i]<=hi;
    }
}
int LCA(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    int u=dep[x]-dep[y];
    for(int i=K-1;i>=0;i--)
        if((u>>i)&1) x=f[i][x];
    if(x==y) return x;
    for(int i=K-1;i>=0;i--)
        if(f[i][x]!=f[i][y]) x=f[i][x],y=f[i][y];
    return f[0][x];
}
bool cmp(int i,int j){
    int x=h[i].size();int y=h[j].size();
    for(int k=0;k<min(x,y);k++){
        if(h[i][k]<h[j][k]) return 1;
        if(h[i][k]>h[j][k]) return 0;
    }return x>y;
    //return h[i]<h[j];
}
/*mt19937 rnd(11);
class FHQ{public:
    int pri[N],rt[N];
    struct{int id,ls,rs;}a[N];
    int Merge(int t1,int t2){
        if(!t1) return t2;
        if(!t2) return t1;
        if(pri[t1]>pri[t2]){
            a[t1].rs=Merge(a[t1].rs,t2);
            return t1;
        }else{
            a[t2].ls=Merge(t1,a[t2].ls);
            return t2;
        }
    }
    void Add(int i){
        a[i].id=mxd[i];
        int w=mxd[i];
        rt[w]=Merge(rt[w],i);
    }
    void Split()
    void Delete(int i){
        int w=a[i].id;rt[w]=0;
        w=1;
        for(auto j:h[i])
            w=max(w,a[j].id+1);
        int t1,t2;
        Split(rt[w],i,t1,t2);
    }
}T;*/
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cid=read();n=read();
    for(int i=1;i<n;i++){
        int x=read();int y=read();
        v[x].emplace_back(y);
        v[y].emplace_back(x);
    }
    if(cid<=2){
        for(int i=1;i<=n;i++)
            if(v[i].size()>v[rt].size()) rt=i;
        dfs(rt);
        for(int i=1;i<=n;i++) f[0][i]=fa[i];
        for(int i=1;i<K;i++){
            for(int j=1;j<=n;j++) f[i][j]=f[i-1][f[i-1][j]];}
    }else{
        for(int t=1;t<=n;t++){
            rt=t;
            for(int i=1;i<=n;i++)
                dep[i]=fa[i]=mxd[i]=0;
            dfs(t);
            for(int i=1;i<=n;i++) g[i].clear();
            for(int i=1;i<=n;i++) g[mxd[i]].emplace_back(i);
            int nw=n;
            for(int i=1;i<=n && nw;i++){
                nw-=g[i].size();
                for(auto j:g[i]){
                    h[j].clear();
                    for(auto k:v[j]){
                        if(fa[j]==k) continue;
                        h[j].emplace_back(rk[t][k]);
                    }sort(h[j].begin(),h[j].end());
                }//random_shuffle(g[i].begin(),g[i].end());
                sort(g[i].begin(),g[i].end(),cmp);
                int cnt=0,cpt=0;
                for(int j=0;j<g[i].size();j++){
                    int k=g[i][j];cnt++;
                    if(j){
                        if(h[g[i][j-1]]!=h[k]) cpt=cnt;
                    }else cpt=cnt;
                    rk[t][k]=nw+cpt;
                }
            }
            /*for(int i=1;i<=n;i++)
                cout<<rk[t][i]<<' ';
            cout<<'\n';*/
        }
    }
    int q=read();
    for(int Q=1;Q<=q;Q++){
        int x=read();int y=read();
        int xo=read();int yo=read();
        int hi=read();
        if(x==y){printf("1\n");continue;}
        int res=0;
        if(cid==2){
            if(xo && yo){
                int z=LCA(x,y);
                res=dep[x]+dep[y]-dep[z]*2+1;
            }else if(xo^yo){res=1;}else{res=0;}
            printf("%d\n",res);continue;
        }
        vector<int> g;
        g.emplace_back(x);
        g.emplace_back(y);
        int xl=0,xr=0,yl=1,yr=1;
        if(xo || yo){
            while(x!=y){
                if(dep[x]<dep[y]) swap(x,y);
                x=fa[x];if(x!=y) g.emplace_back(x);
            }
            if(xo) xl=0,xr=g.size()-1;
            if(yo) yl=0,yr=g.size()-1;
        }
        for(int i=xl;i<=xr;i++)
            for(int j=yl;j<=yr;j++) res+=solve(g[i],g[j],hi);
        printf("%lld\n",res);
    }
    return 0;
}
int read(){
    int Ca=0;char Cr=' ';
    while(Cr<'0' || Cr>'9') Cr=getchar();
    while(Cr>='0' && Cr<='9'){Ca=Ca*10+(Cr-'0');Cr=getchar();}
    return Ca;
}
