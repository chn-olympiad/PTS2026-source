#include <bits/stdc++.h>

const int N  = 2050;

struct query {
    int s,t,ox,oy,r;
    int id;
    int ans;
}q[100050];

int c;
int n,m;
std::vector<int> vt[N];
int a[N];
int dep[N],num[N];
int f[N],father[N];
void dfs(int u,int fa) {
    father[u]=fa;
    dep[u]=1;
    for(auto v : vt[u]) {
        if(v==fa) continue;
        dfs(v,u);
        dep[u]=dep[v]+1;
    }
    for(auto v : vt[u]) {
        if(v==fa) continue;
        if(dep[v]==dep[u]-1) ++num[u];
    }
}

std::vector<std::pair<int,int> > vx(N),vy(N);
void dfs2(int u) {
    vx.push_back(std::make_pair(dep[u],num[u]));
    for(auto v: vt[u]) {
        if(v==father[u]) continue;
        dfs2(v);
    }
}
void dfs3(int u) {
    vy.push_back(std::make_pair(dep[u],num[u]));
    for(auto v: vt[u]) {
        if(v==father[u]) continue;
        dfs3(v);
    }
}

bool check(int x,int y) {//x>y
    vx.clear();
    vy.clear();
    dfs2(x);
    dfs3(y);
    // for(auto v: vx) {
    //     printf("%d %d\n",v.first,v.second);
    // }
    for(int i=0;i<std::min(vx.size(),vy.size());i++) {
        if(vx[i].first>vy[i].first) return true;
        else if(vx[i].first==vy[i].first&&vx[i].second>vy[i].second) return true;
    }
    return vx.size()>vy.size();
}

int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1;i<n;i++) {
        int u,v;
        scanf("%d%d",&u,&v);
        vt[u].push_back(v);
        vt[v].push_back(u);
    }
    scanf("%d",&m);
    for(int i=1;i<=m;i++) {
        scanf("%d%d%d%d%d",&q[i].s,&q[i].t,&q[i].ox,&q[i].oy,&q[i].r);
        if(c==15||c==16||c==17) {
            std::swap(q[i].s,q[i].t);
            std::swap(q[i].ox,q[i].oy);
        }
        q[i].id=i;
    }
    std::sort(q+1,q+m+1,[](query x,query y){return x.s<y.s;});
    int rank[N];
    int real[N];
    for(int i=1;i<=m;i++) {
        int root=q[i].s;
        if(i==1||q[i].s!=q[i-1].s) {
            dfs(root,0);
            for(int j=1;j<=n;j++) rank[j]=j;
            std::sort(rank+1,rank+n+1,check);
        }
        for(int j=1;j<=n;j++) {
            if(rank[j]==q[i].t) {
                real[i]=j;
                // q[i].ans=(j<=q[i].r);
            }
        }
        for(int j=1;j<n;j++) 
            if(!check(rank[j],rank[j+1])) real[rank[j]]=real[j+1];
        int res=0;
        // for(int j=1;j<=n;j++) {
        //     if(rank[j]==q[i].t) {
        //         q[i].ans=(j<=q[i].r);
        //     }
        // }
        q[i].ans=rank[i]<=q[i].r;
    }
    std::sort(q+1,q+m+1,[](query x,query y){return x.id<y.id;});
    for(int i=1;i<=m;i++) {
        printf("%d\n",q[i].ans);
    }
    return 0;
}