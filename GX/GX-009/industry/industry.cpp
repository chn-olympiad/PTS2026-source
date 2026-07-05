#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=2e5+10;
const int inf=1e9+10;

inline void read(int &x) {
    x=0;
    char ch=getchar();
    while (ch<48) ch=getchar();
    while (ch>=48) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
}

int n,m;

struct Code1 {
    int d[N],st[10],ed[10];
    inline bool check(int x,int y,int rt,int r) {
        int res=-1;
        if (x==rt) {
            if (y==rt) res=1;
            else res=2;
        }
        else {
            if (x==y) res=1;
            else if (y==rt) res=2;
            else res=3;
        }
        return res<=r;
    }

    inline void solve() {
        read(n);
        f(i,2,n) {
            int u,v;read(u);read(v);
            d[u]++;d[v]++;
        }
        read(m);
        int rt=0;
        f(i,1,n) if (d[i]>1) rt=i;
        while (m--) {
            int s,t,ox,oy,r,res=0;
            read(s);read(t);read(ox);read(oy);read(r);
            int tp1=0,tp2=0;
            if (s==t) st[++tp1]=s,ed[++tp2]=t;
            else {
                if (ox) {
                    st[1]=s,st[2]=t;tp1=2;
                    if (s!=rt&&t!=rt) st[++tp1]=rt;
                }
                else st[++tp1]=s;
                if (oy) {
                    ed[1]=s;ed[2]=t;tp2=2;
                    if (s!=rt&&t!=rt) ed[++tp2]=rt;
                }
                else ed[++tp2]=t;
            }
            f(i,1,tp1) f(j,1,tp2) res+=check(st[i],ed[j],rt,r);
            printf("%d\n",res);
        }
    }
}tmp1;

struct Code2 {
    vector<int> e[N];
    int f[N][20],dep[N];

    inline void dfs(int now,int fa) {
        dep[now]=dep[fa]+1;
        f[now][0]=fa;
        f(i,1,18) f[now][i]=f[f[now][i-1]][i-1];
        for (int v:e[now]) if (v!=fa) dfs(v,now);
    }

    inline int lca(int x,int y) {
        if (dep[x]<dep[y]) swap(x,y);
        F(i,18,0) if (dep[f[x][i]]>=dep[y]) x=f[x][i];
        if (x==y) return x;
        F(i,18,0) if (f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
        return f[x][0];
    }

    inline int dis(int x,int y) {
        int k=lca(x,y);
        return dep[x]+dep[y]-dep[k]*2+1;
    }

    inline void solve() {
        read(n);
        f(i,2,n) {
            int u,v;read(u);read(v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        read(m);
        while (m--) {
            int s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            if (s==t) puts("1");
            else if (ox&&oy) printf("%d\n",dis(s,t));
            else if (!ox&&!oy) puts("0");
            else puts("1");
        }
    }
}tmp2;

const int N0=20+10;
struct Code3 {
    vector<int> e[N0],son[N0];
    int E[N0][N0],vis[N0][N0],mxd[N0];

    inline void c_dep(int now,int fa) {
        mxd[now]=1;
        for (int v:e[now]) {
            if (v==fa) continue;
            c_dep(v,now);
            mxd[now]=max(mxd[now],mxd[v]+1);
            son[now].push_back(v);
        }
    }

    inline void dfs(int x,int y) {
        if (vis[y][x]) {
            vis[x][y]=1;
            if (E[y][x]==-1) E[x][y]=-1;
            else E[x][y]=(E[y][x]^1);
            return;
        }
        vis[x][y]=1;
        if (x==y) return E[x][y]=-1,void();
        if (mxd[x]!=mxd[y]) return E[x][y]=(mxd[x]>mxd[y]),void();
        if (son[x].empty()&&son[y].empty()) return E[x][y]=-1,void();
        int s1=son[x].size(),s2=son[y].size();
        int L=min(s1,s2);
        vector<int> did1,did2;
        did1.resize(n+1);
        did2.resize(n+1);
        for (int k1:son[x]) for (int k2:son[x]) if (!vis[k1][k2]) dfs(k1,k2);
        for (int k1:son[y]) for (int k2:son[y]) if (!vis[k1][k2]) dfs(k1,k2);
        f(i,1,L) {
            int sx=0,sy=0;
            for (int k:son[x]) {
                if (did1[k]) continue;
                int flag=1;
                for (int k2:son[x]) {
                    if (did1[k2]) continue;
                    if (E[k][k2]!=-1) flag&=E[k][k2];
                }
                if (flag) {sx=k;break;}
            }
            for (int k:son[y]) {
                if (did2[k]) continue;
                int flag=1;
                for (int k2:son[y]) {
                    if (did2[k2]) continue;
                    if (E[k][k2]!=-1) flag&=E[k][k2];
                }
                if (flag) {sy=k;break;}
            }
            if (!vis[sx][sy]) dfs(sx,sy);
            if (E[sx][sy]!=-1) return E[x][y]=E[sx][sy],void();
        }
        if (s1==s2) return E[x][y]=-1,void();
        return E[x][y]=(s1>s2),void();
    }

    inline void solve() {
        read(n);
        f(i,2,n) {
            int u,v;read(u);read(v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        read(m);
        while (m--) {
            int s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            c_dep(s,0);
            f(i,1,n) f(j,1,n) if (!vis[i][j]) dfs(i,j);
            int res=0;
            f(i,1,n) if (E[i][t]!=-1) res+=E[i][t];
            if (res+1<=r) puts("1");
            else puts("0");
            f(i,1,n) {
                son[i].clear();
                mxd[i]=0;
                f(j,1,n) vis[i][j]=E[i][j]=0;
            }
        }
    }
}tmp3;

int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;read(C);
    if (C==1) return tmp1.solve(),0;
    if (C==2) return tmp2.solve(),0;
    if (C==5||C==6) return tmp3.solve(),0;
    return 0;
}
