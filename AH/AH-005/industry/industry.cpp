#include<bits/stdc++.h>
using namespace std;
namespace sub1{
    const int Maxn=100005;
    int n,m,u[Maxn],rt,v[Maxn],deg[Maxn];
    int p[Maxn],pcnt,q[Maxn],qcnt;
    int calc(int a,int b){
        if (a==b) return 1;
        if (a==rt||b==rt) return 2;
        return 3;
    }
    void work(){
        scanf("%d",&n);
        for(int i=1;i<n;++i){scanf("%d%d",u+i,v+i);++deg[u[i]];++deg[v[i]];}
        for(int i=1;i<=n;++i) if (deg[i]==n-1){rt=i;break;}
        scanf("%d",&m);
        for(int i=1,s,t,ox,oy,r;i<=m;++i){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if (ox==0) p[pcnt=1]=s;
            else if (ox==1){
                if (s==t) p[pcnt=1]=s;
                else if (s==rt||t==rt){p[pcnt=1]=s;p[++pcnt]=t;}
                else{p[pcnt=1]=rt;p[++pcnt]=s;p[++pcnt]=t;}
            }
            if (oy==0) q[qcnt=1]=t;
            else if (oy==1){
                if (s==t) q[qcnt=1]=s;
                else if (s==rt||t==rt){q[qcnt=1]=s;q[++qcnt]=t;}
                else{q[qcnt=1]=rt;q[++qcnt]=s;q[++qcnt]=t;}
            }
            int ans=0;
            for(int j=1;j<=pcnt;++j) for(int k=1;k<=qcnt;++k) if (calc(p[j],q[k])<=r) ++ans;
            printf("%d\n",ans);
        }
    }
}
namespace sub2{
    const int Maxlog=20,Maxn=100005;
    int dfn[Maxn],st[Maxlog][Maxn],n,m,dfc,fa[Maxn],sz[Maxn],dep[Maxn];
    vector<int> G[Maxn];
    int mnd(int u,int v){return dep[u]<dep[v]?u:v;}
    void dfs(int u){
        st[0][dfn[u]=(++dfc)]=u;sz[u]=1;
        for(int v:G[u]) if (v!=fa[u]){fa[v]=u;dep[v]=dep[u]+1;dfs(v);sz[u]+=sz[v];}
    }
    int LCA(int u,int v){
        if (u==v) return u;
        u=dfn[u];v=dfn[v];if (u>v) swap(u,v);
        int k=31-__builtin_clz(v-u);return fa[mnd(st[k][u+1],st[k][v-(1<<k)+1])];
    }
    int dis(int u,int v){return dep[u]+dep[v]-2*dep[LCA(u,v)]+1;}
    void work(){
        scanf("%d",&n);
        for(int i=1,u,v;i<n;++i){scanf("%d%d",&u,&v);G[u].push_back(v);G[v].push_back(u);}
        dfs(1);scanf("%d",&m);
        for(int i=1;i<=18;++i) for(int j=1;j+(1<<i)-1<=n;++j) st[i][j]=mnd(st[i-1][j],st[i-1][j+(1<<(i-1))]);
        for(int i=1,s,t,ox,oy,r;i<=m;++i){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if (ox==0&&oy==0) printf("%d\n",s==t);
            else if (ox==0||oy==0) printf("1\n");
            else printf("%d\n",dis(s,t));
        }
    }
}
namespace sub3{
    const int Maxn=6005;
    int cm[Maxn][Maxn],u[Maxn],v[Maxn],cnt,n,m,rnk[Maxn][Maxn];
    vector<int> G[Maxn],H[Maxn];
    bool vis[Maxn];
    int cmp(int i,int j);
    int ncmp(int i,int j){return cmp(i,j)==1;}
    map<pair<int,int>,int> mp;
    int getid(int a,int b){return mp[make_pair(a,b)];}
    void Init(int i){
        if (vis[i]) return ;
        for(int w:G[u[i]]) if (w!=v[i]) H[i].push_back(getid(w,u[i]));
        sort(H[i].begin(),H[i].end(),ncmp);vis[i]=1;
    }
    int cmp(int i,int j){
        if (i==j) return 0;
        int flg=1;
        if (i>j) swap(i,j),flg=-1;
        if (cm[i][j]!=-2) return cm[i][j]*flg;
        Init(i);Init(j);
        int a=H[i].size(),b=H[j].size();
        for(int c=0;c<min(a,b);++c) if (cmp(H[i][c],H[j][c])!=0) return flg*(cm[i][j]=cmp(H[i][c],H[j][c]));
        if (a<b) cm[i][j]=-1;
        else if (a==b) cm[i][j]=0;
        else cm[i][j]=1;
        return cm[i][j]*flg;
    }
    int fa[Maxn];
    void dfs(int u){for(int v:G[u]) if (v!=fa[u]){fa[v]=u;dfs(v);}}
    void work(){
        scanf("%d",&n);
        for(int i=1;i<n;++i){scanf("%d%d",u+i,v+i);G[u[i]].push_back(v[i]);G[v[i]].push_back(u[i]);}
        cnt=n-1;
        for(int i=1;i<n;++i){u[++cnt]=v[i];v[cnt]=u[i];}
        for(int i=1;i<=n;++i){u[++cnt]=i;v[cnt]=0;}
        for(int i=1;i<=cnt;++i) mp[make_pair(u[i],v[i])]=i;
        for(int i=1;i<=cnt;++i) for(int j=i+1;j<=cnt;++j) cm[i][j]=-2;
        dfs(1);scanf("%d",&m);
        for(int i=1,s,t,ox,oy,r;i<=m;++i){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            fa[s]=0;dfs(s);int ans=1;
            for(int j=1;j<=n;++j) if (j!=t&&cmp(getid(j,fa[j]),getid(t,fa[t]))==1) ++ans;
            printf("%d\n",(ans<=r));
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;scanf("%d",&c);
    if (c==1) sub1::work();
    else if (c==2) sub2::work();
    else if (5<=c&&c<=8) sub3::work();
    return 0;
}