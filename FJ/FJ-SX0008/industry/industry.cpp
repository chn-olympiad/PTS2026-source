#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstdlib>
#define N 100005
#define LGN 20
using namespace std;

int cxk,n,m;
int tot,head[N],nxt[N*2],ver[N*2];
void insert(int x,int y) {
    ver[++tot]=y,nxt[tot]=head[x],head[x]=tot;
}
namespace sub1 {
    void solve() {
        int rt=1;
        for(int i=1;i<=n;i++) {
            if(nxt[head[i]]) {rt=i; break;}
        }
        for(int i=1,x,y,p,q,r;i<=m;i++) {
            scanf("%d%d%d%d%d",&x,&y,&p,&q,&r);
            vector<int> X,Y;
            if(!p) X.push_back(x);
            else {
                if(x==y) X.push_back(x);
                else {
                    X.push_back(rt);
                    if(x!=rt) X.push_back(x);
                    if(y!=rt) X.push_back(y);
                }
            }
            if(!q) Y.push_back(y);
            else {
                if(x==y) Y.push_back(x);
                else {
                    Y.push_back(rt);
                    if(x!=rt) Y.push_back(x);
                    if(y!=rt) Y.push_back(y);
                }
            }
            int res=0;
            for(auto u:X) for(auto v:Y) {
                if(u==rt) {
                    int rk=v==rt?1:2;
                    res+=rk<=r;
                } else {
                    int rk=v==u?1:v==rt?2:3;
                    res+=rk<=r;
                }
            }
            printf("%d\n",res);
        }
    }
}
namespace sub2 {
    int dep[N],lgd[N],anc[N][LGN];
    void dfs(int x,int fa) {
        anc[x][0]=fa;
        for(int &i=lgd[x]=0;anc[x][i+1]=anc[anc[x][i]][i];i++);
        for(int i=head[x],y;i;i=nxt[i])
            if((y=ver[i])!=fa) dep[y]=dep[x]+1,dfs(y,x);
    }
    int lca(int x,int y) {
        if(dep[x]<dep[y]) swap(x,y);
        for(int i=lgd[x];~i;i--) if(dep[x]-(1<<i)>=dep[y]) x=anc[x][i];
        if(x==y) return x;
        for(int i=lgd[x];~i;i--) if(anc[x][i]!=anc[y][i]) x=anc[x][i],y=anc[y][i];
        return anc[x][0];
    }
    int dis(int x,int y) {
        return dep[x]+dep[y]-2*dep[lca(x,y)];
    }
    void solve() {
        dfs(1,0);
        for(int i=1,x,y,p,q,r;i<=m;i++) {
            scanf("%d%d%d%d%d",&x,&y,&p,&q,&r);
            if(!p&&!q) {
                printf("%d\n",x==y);
            }
            else if(p&&q) {
                printf("%d\n",dis(x,y)+1);
            }
            else {
                puts("1");
            }
        }
    }
}
namespace sub3 {
    #define N2 5005
    int c[N2][N2],ans[N];
    struct que {
        int x,r,id;
        que() {}
        que(int u,int v,int w) {x=u,r=v,id=w;}
    };
    vector<que> qry[N];
    vector<int> son[N];
    void out(vector<int> vec) {
        for(auto u:vec) printf("%d ",u);
        puts("");
    }
    int comp(vector<int> x,vector<int> y) {
        int s1=x.size(),s2=y.size(),k=min(s1,s2);
        for(int i=0;i<k;i++) if(c[x[i]][y[i]]) return c[x[i]][y[i]];
        return s1>s2?1:s1<s2?-1:0;
    }
    void get(int x,int fa,int r,vector<int> &vec) {
        if(x!=r) vec.push_back(x);
        for(int i=head[x],y;i;i=nxt[i])
            if((y=ver[i])!=fa) get(y,x,r,vec);
    }
    void Get(int x,int fa,vector<int> &vec) {
        vec.clear();
        get(x,fa,x,vec);
        sort(vec.begin(),vec.end(),[&](int x,int y)->bool {
            return c[x][y];
        });
        for(int i=1;i<=n;i++) c[x][i]=comp(vec,son[i]),c[i][x]=-c[x][i];
    }
    void dfs1(int x,int fa) {
        Get(x,fa,son[x]);
        for(int i=head[x],y;i;i=nxt[i])
            if((y=ver[i])!=fa) dfs1(y,x);
    }
    void dp(int x,int fa) {
        for(int i=head[x],y;i;i=nxt[i]) {
            if((y=ver[i])!=fa) dp(y,x);
        }
        for(int i=1;i<=n;i++) c[x][i]=comp(son[x],son[i]);
    }
    void dfs2(int x,int fa) {
        dfs1(x,0),dp(x,0);
        for(auto u:qry[x]) {
            int rk=1;
            for(int i=1;i<=n;i++) if(i!=u.x) {
                rk+=c[i][u.x];
            }
            // printf("# %d %d\n",u.id,rk);
            ans[u.id]=rk<=u.r;
        }
        for(int i=head[x],y;i;i=nxt[i]) {
            if((y=ver[i])==fa) continue;
            // Get(x,y,son[x]),Get(y,0,son[y]);
            dfs2(y,x);
        }
    }
    void solve() {
        dfs1(1,0),dp(1,0);
        for(int i=1,x,y,p,q,r;i<=m;i++) {
            scanf("%d%d%d%d%d",&x,&y,&p,&q,&r);
            qry[x].emplace_back(y,r,i);
        }
        // for(int i=1;i<=n;i++) {
        //     for(int j=1;j<=n;j++) {
        //         printf("%d ",c[i][j]);
        //     }
        //     puts("");
        // }
        dfs2(1,0);
        for(int i=1;i<=m;i++) printf("%d\n",ans[i]);
    }
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&cxk,&n);
    for(int i=1,x,y;i<n;i++)
        scanf("%d%d",&x,&y),insert(x,y),insert(y,x);
    scanf("%d",&m);
    if(cxk==1) sub1::solve();
    else if(cxk==2) sub2::solve();
    else sub3::solve();
    return 0;
}