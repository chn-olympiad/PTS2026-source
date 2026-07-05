#include <bits/stdc++.h>
using namespace std;
typedef pair <int,int> prr;
const int N=110000,B=20;
int cid;
int n,q;
vector <int> e[N];
int fa[N],dep[N];
int nw,dfn[N];
prr st[B][N];
inline int lca(int x,int y){
    if(x==y)
        return x;
    x=dfn[x],y=dfn[y];
    if(x>y)
        swap(x,y);
    x++;
    int len=__lg(y-x+1);
    return min(st[len][x],st[len][y-(1<<len)+1]).second;
}
inline int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
namespace spa{
    void dfs(int x){
        dfn[x]=++nw;
        st[0][dfn[x]]={dep[x],fa[x]};
        for(int y:e[x]){
            if(y==fa[x])
                continue;
            fa[y]=x;
            dep[y]=dep[x]+1;
            dfs(y);
        }
    }
    void work(){
        dfs(1);
        for(int p=1;(1<<p)<=n;p++)
            for(int i=1;i+(1<<(p-1))<=n;i++)
                st[p][i]=min(st[p-1][i],st[p-1][i+(1<<(p-1))]);
    }
}
int p[N];
namespace spb{
    int fa[N];
    int d[N];
    void dfs(int x){
        d[x]=1;
        for(int y:e[x]){
            if(y==fa[x])
                continue;
            fa[y]=x;
            dfs(y);
            d[x]=max(d[x],d[y]+1);
        }
    }
    vector <int> a[N];
    vector <int> b[N];
    bool cmp(int x,int y){
        for(int i=0;i<(int)min(b[x].size(),b[y].size());i++)
            if(b[x][i]!=b[y][i])
                return b[x][i]<b[y][i];
        return b[x].size()<b[y].size();
    }
    int t,w[N],c[N];
    void work(int root){
        fa[root]=0;
        dfs(root);
        t=0;
        for(int i=1;i<=n;i++)
            a[i].clear();
        for(int i=1;i<=n;i++)
            a[d[i]].push_back(i);
        for(int i=1;i<=n;i++){
            for(int x:a[i]){
                b[x].clear();
                for(int y:e[x]){
                    if(y==fa[x])
                        continue;
                    b[x].push_back(w[y]);
                }
                sort(b[x].begin(),b[x].end(),[](const int x,const int y){
                    return x>y;
                });
            }
            sort(a[i].begin(),a[i].end(),cmp);
            for(int j=0;j<(int)a[i].size();j++){
                if(j==0||b[a[i][j-1]]!=b[a[i][j]])
                    t++;
                w[a[i][j]]=t;
            }
        }
        for(int i=1;i<=n;i++)
            w[i]=t-w[i]+1;
        for(int i=1;i<=n;i++)
            c[i]=0;
        for(int i=1;i<=n;i++)
            c[w[i]]++;
        for(int i=1;i<=n;i++)
            c[i]+=c[i-1];
        for(int i=1;i<=n;i++)
            p[i]=c[w[i]-1]+1;
    }
}
namespace sp1{
    int root;
    inline int calc(int x,int y){
        if(x==root){
            if(y==x)
                return 1;
            else
                return 2;
        }
        else{
            if(y==x)
                return 1;
            else if(y==root)
                return 2;
            else
                return 3;
        }
    }
    void work(){
        for(int i=1;i<=n;i++)
            if((int)e[i].size()==n-1)
                root=i;
        while(q--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector <int> vecl;
            if(ox==0)
                vecl.push_back(s);
            else{
                vecl.push_back(s);
                if(s!=t)
                    vecl.push_back(t);
                if(s!=t&&s!=root&&t!=root)
                    vecl.push_back(root);
            }
            vector <int> vecr;
            if(oy==0)
                vecr.push_back(t);
            else{
                vecr.push_back(t);
                if(s!=t)
                    vecr.push_back(s);
                if(s!=t&&s!=root&&t!=root)
                    vecr.push_back(root);
            }
            int ans=0;
            for(int x:vecl)
                for(int y:vecr)
                    ans+=calc(x,y)<=r;
            printf("%d\n",ans);
        }
    }
}
namespace sp2{
    void work(){
        while(q--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==0&&oy==0)
                printf("%d\n",s==t);
            if(ox==0&&oy==1)
                printf("1\n");
            if(ox==1&&oy==0)
                printf("1\n");
            if(ox==1&&oy==1)
                printf("%d\n",dis(s,t));
        }
    }
}
namespace sp3{
    int f[N],g[N],d[N];
    void dfs1(int x){
        f[x]=1;
        for(int y:e[x]){
            if(y==fa[x])
                continue;
            dfs1(y);
            f[x]=max(f[x],f[y]+1);
        }
    }
    void dfs2(int x){
        int mx=0,cmx=0;
        for(int y:e[x]){
            if(y==fa[x])
                continue;
            cmx=max(cmx,f[y]+1);
            if(mx<cmx)
                swap(mx,cmx);
        }
        for(int y:e[x]){
            if(y==fa[x])
                continue;
            g[y]=g[x]+1;
            if(f[y]+1!=mx)
                g[y]=max(g[y],mx+1);
            else
                g[y]=max(g[y],cmx+1);
            dfs2(y);
        }
    }
    void work(){
        dfs1(1);
        g[1]=1;
        dfs2(1);
        for(int i=1;i<=n;i++)
            d[i]=max(f[i],g[i]);
        int root=0;
        for(int i=1;i<=n;i++)
            if(root==0||d[i]<d[root])
                root=i;
        int cnt=0;
        for(int i=1;i<=n;i++)
            cnt+=d[i]==d[root];
        if(cnt>=2)
            root=0;
        if(root)
            spb::work(root);
        while(q--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(s==t)
                printf("1\n");
            else if(dis(s,t)==2){
                if(s==root)
                    printf("%d\n",p[t]==2);
                else
                    printf("%d\n",d[t]<=d[s]);
            }
            else
                printf("0\n");
        }
    }
}
namespace sp4{
    void work(){
        while(q--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            spb::work(s);
            printf("%d\n",p[t]<=r);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&cid);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    scanf("%d",&q);
    if(cid==1){
        sp1::work();
        return 0;
    }
    spa::work();
    if(cid==2){
        sp2::work();
        return 0;
    }
    if(cid==3||cid==4){
        sp3::work();
        return 0;
    }
    if(cid==5||cid==6||cid==7||cid==8||cid==0){
        sp4::work();
        return 0;
    }
    return 0;
}