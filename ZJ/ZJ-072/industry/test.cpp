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
const int N=2e5+5;
int head[N],deg[N],len;
struct node {
    int to,nxt;
}; node edge[N<<1];
void add_edge(int u,int v) {
    edge[++len]={v,head[u]}; head[u]=len; ++deg[v];
}
map<vector<int>,int> bl;
int t[N],p[N],rp[N],tot;
vector<int> vec[N];
int cc=0;
unordered_map<int,bool> c[N];
bool cmp(int x,int y) {
    if(c[x].count(y))
        return c[x][y];
    ++cc;
    printf("(%d,%d)\n",x,y);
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
            tvec.push_back(t[v]);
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
    t[u]=id;
}
void solve() {
    int n;
    scanf("%d",&n);
    rep(i,2,n) {
        int u,v;
        scanf("%d%d",&u,&v);
        add_edge(u,v);
        add_edge(v,u);
    }
    rep(i,1,100)
        dfs(i,0,i);
    sort(p+1,p+tot+1,cmp);
    debug("cc = %d\n",cc);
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