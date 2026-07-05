#include<bits/stdc++.h>
#define ull unsigned long long
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define chkmin(a,b) a=min(a,b)
#define chkmax(a,b) a=max(a,b)
#define cl(f,x) memset(f,x,sizeof(f))
using namespace std;
void file_IO() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
}
bool M1;
int _;
const int N=6e3+5,M=1e5+5;
int head[M],deg[M],len;
struct node {
    int to,nxt;
}; node edge[M<<1];
void add_edge(int u,int v) {
    edge[++len]={v,head[u]}; head[u]=len; ++deg[v];
}
map<vector<int>,int> bl;
int cnt[N][N],pre[N][N],t[N][N],p[N],rp[N],tot;
vector<int> vec[N];
int c[N][N];
int cc=0;
bool cmp(int x,int y) {
    if(c[x][y]!=-1)
        return c[x][y];
    ++cc;
    int ans=0;
    while(ans<(int)vec[x].size()&&ans<(int)vec[y].size()&&vec[x][ans]==vec[y][ans])
        ++ans;
    if(ans==(int)vec[x].size())
        c[x][y]=false;
    else if(ans==(int)vec[y].size())
        c[x][y]=true;
    else 
        c[x][y]=cmp(vec[x][ans],vec[y][ans]);
    return c[x][y];
}
void dfs(int u,int fa,int x) {
    vector<int> tvec;
    for(int i=head[u];i;i=edge[i].nxt) {
        int v=edge[i].to;
        if(v!=fa) {
            dfs(v,u,x);
            tvec.push_back(t[x][v]);
        }
    }
    sort(tvec.begin(),tvec.end(),cmp);
    int &id=bl[tvec];
    if(!id) {
        id=++tot;
        // debug("%d tot = %d\n",x,tot);
        p[tot]=tot;
        vec[tot]=tvec;
    }
    // debug("(%d,%d) = %d\n",x,u,id);
    t[x][u]=id;
    ++cnt[x][id];
}
int pa[M],d[M];
void dfs(int u,int fa) {
    pa[u]=fa; d[u]=d[fa]+1;
    for(int i=head[u];i;i=edge[i].nxt) {
        int v=edge[i].to;
        if(v!=fa)
            dfs(v,u);
    }
}
int calc(int u,int v) {
    if(u==v)
        return 1;
    if(d[u]>d[v])
        swap(u,v);
    return calc(u,pa[v])+1;
}
void solve() {
    cl(c,-1);
    int n;
    scanf("%d",&n);
    rep(i,2,n) {
        int u,v;
        scanf("%d%d",&u,&v);
        add_edge(u,v);
        add_edge(v,u);
    }
    if(_==1) {
        int rt=1;
        rep(i,1,n) {
            if(deg[i]>deg[rt])
                rt=i;
        }
        int q;
        scanf("%d",&q);
        while(q--) {
            int u,v,opu,opv,x;
            scanf("%d%d%d%d%d",&u,&v,&opu,&opv,&x);
            int res=0;
            vector<int> vecu,vecv;
            vecu.push_back(u);
            vecv.push_back(v);
            if(opu&&u!=v) {
                vecu.push_back(v);
                if(u!=rt&&v!=rt)
                    vecu.push_back(rt);
            }
            if(opv&&u!=v) {
                vecv.push_back(u);
                if(u!=rt&&v!=rt)
                    vecv.push_back(rt);
            }
            for(auto u:vecu) {
                for(auto v:vecv) {
                    if(u==rt) {
                        if(u==v)
                            ++res;
                        else
                            res+=x!=1;
                    } else {
                        if(u==v)
                            ++res;
                        else if(v==rt)
                            res+=x!=1;
                        else
                            res+=x!=1&&x!=2;
                    }
                }
            }
            printf("%d\n",res);
        }
        return;
    }
    if(_==2) {
        dfs(1,0);
        int q;
        scanf("%d",&q);
        while(q--) {
            int u,v,opu,opv,x;
            scanf("%d%d%d%d%d",&u,&v,&opu,&opv,&x);
            if(opu+opv==0)
                printf("%d\n",(int)(u==v));
            else if(opu+opv==1)
                puts("1");
            else
                printf("%d\n",calc(u,v));
        }
        return;
    }
    rep(i,1,n)
        dfs(i,0,i);
    sort(p+1,p+tot+1,cmp);
    debug("cc = %d\n",cc);
    rep(i,1,tot)
        rp[p[i]]=i;
    rep(i,1,n) {
        rep(j,1,tot)
            pre[i][j]=pre[i][j-1]+cnt[i][p[j]];
    }
    int q;
    scanf("%d",&q);
    while(q--) {
        int u,v,opu,opv,x;
        scanf("%d%d%d%d%d",&u,&v,&opu,&opv,&x);
        // debug("rank of (%d,%d) = %d\n",u,v,1+pre[u][rp[t[u][v]]-1]);
        printf("%d\n",(int)(1+pre[u][rp[t[u][v]]-1]<=x));
    }
}
bool M2;
signed main() {
    file_IO();
    int testcase=1;
    scanf("%d",&_);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}