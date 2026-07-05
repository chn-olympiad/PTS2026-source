#include <bits/stdc++.h>
#define pni pair<node,int>
#define fir first
#define sec second
#define P(x,y) make_pair(x,y)
using namespace std;

const int maxn=1e5+5;
const int maxn0=2e3+5;

struct node{
    vector<node> vec;
    inline bool operator < (node tmp) const{
        for (int i=0;i<min(tmp.vec.size(),vec.size());i++){
            if (vec[i]==tmp.vec[i]) continue;
            else if (vec[i]<tmp.vec[i]) return true;
            else return false;
        }
        if (vec.size()<tmp.vec.size()) return true;
        else return false;
    }
    inline bool operator == (node tmp) const{
        for (int i=0;i<min(tmp.vec.size(),vec.size());i++){
            if (vec[i]==tmp.vec[i]) continue;
            else return false;
        }
        if (vec.size()==tmp.vec.size()) return true;
        else return false;
    }
    inline void print(){
        if (!vec.size()) printf("X");
        else{
            printf("{");
            for (int i=0;i<vec.size();i++){
                vec[i].print();
                if (i+1!=vec.size()) printf(",");
            }
            printf("}");
        }
    }
}A[maxn];
pni srt[maxn];
int f[maxn0][maxn0];

int C,n,m;
vector<int> G[maxn];

inline void dfs(int x,int f){
    for (int i=0;i<G[x].size();i++){
        int v=G[x][i];
        if (v==f) continue;
        dfs(v,x);
        A[x].vec.push_back(A[v]);
    }
    sort(A[x].vec.begin(),A[x].vec.end());
    reverse(A[x].vec.begin(),A[x].vec.end());
}

namespace solveA{
    int rt;
    inline int getf(int x,int y){
        if (x==rt){
            if (y==rt) return 1;
            else return 2;
        }else{
            if (x==y) return 1;
            if (y==rt) return 2;
            return 3;
        }
    }
    inline void solve(){
        for (int i=1;i<=n;i++) if (G[i].size()!=1) rt=i;
        scanf("%d",&m);
        for (int T=1,s,t,ox,oy,r;T<=m;T++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int> nx; nx.clear();
            vector<int> ny; ny.clear();
            if (s==t){
                nx.push_back(s);
                ny.push_back(t);
            }else{
                if (s==rt || t==rt){
                    if (ox) nx={s,t};
                    else nx={s};
                    if (oy) ny={s,t};
                    else ny={t};
                }else{
                    if (ox) nx={s,rt,t};
                    else nx={s};
                    if (oy) ny={s,rt,t};
                    else ny={t};
                }
            }
            int ans=0;
            for (int i=0;i<nx.size();i++){
                for (int j=0;j<ny.size();j++){
                    int u=nx[i],v=ny[j];
                    ans+=(getf(u,v)<=r);
                }
            }
            printf("%d\n",ans);
        }
    }
}

int tim,dep[maxn],siz[maxn],son[maxn],fa[maxn],dfn[maxn],top[maxn];
inline void dfs0(int x,int f,int d){
    fa[x]=f,dep[x]=d,siz[x]=1;
    int maxx=-1;
    for (int i=0;i<G[x].size();i++){
        int v=G[x][i];
        if(v==f) continue;
        dfs0(v,x,d+1);
        siz[x]+=siz[v];
        if (siz[v]>maxx){
            maxx=siz[v];
            son[x]=v;
        }
    }
}
inline void dfs1(int x,int topf){
    top[x]=topf;
    dfn[x]=++tim;
    if (son[x]) dfs1(son[x],topf);
    for (int i=0;i<G[x].size();i++){
        int v=G[x][i];
        if(v==fa[x] || v==son[x]) continue;
        dfs1(v,v);
    }
}
inline int getdis(int x,int y){
    int dis=dep[x]+dep[y]+1;
    while (top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=fa[top[x]];
    }
    if (dep[x]<dep[y]) swap(x,y);
    dis-=2*dep[y];
    return dis;
}
namespace solveB{
    inline void solve(){
        scanf("%d",&m);
        for (int i=1,s,t,ox,oy,r;i<=m;i++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if (ox==0 && oy==0){
                printf("%d\n",(s==t));
            }else if (ox==1 && oy==0){
                printf("1\n");
            }else if (ox==0 && oy==1){
                printf("1\n");
            }else{
                printf("%d\n",getdis(s,t));
            }
        }
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    scanf("%d%d",&C,&n);
    for (int i=1,u,v;i<n;i++){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }

    dfs0(1,0,1);
    dfs1(1,1);

    if (C==1){
        solveA::solve();
        return 0;
    }
    if (C==2){
        solveB::solve();
        return 0;
    }

    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++) A[j].vec.clear();
        dfs(i,0);
        for (int j=1;j<=n;j++) srt[j]=P(A[j],j);
        sort(srt+1,srt+n+1);
        int pre=n+1;
        for (int j=n;j>=1;j--){
            while (pre>1 && srt[j].fir<srt[pre-1].fir) pre--;
            f[i][srt[j].sec]=n-pre+2;
        }
        if (i==8){
            //for (int j=1;j<=n;j++) A[j].print(),putchar('\n');
        }
    }
    scanf("%d",&m);
    for (int T=1,s,t,os,ot,r;T<=m;T++){
        scanf("%d%d%d%d%d",&s,&t,&os,&ot,&r);
        printf("%d\n",f[s][t]<=r);
    }

    return 0;
}
