#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<algorithm>
using std::cin;
using std::cout;
#define db(x...) fprintf(stderr,x)
struct Code {
    Code() {
        freopen("industry.in","r",stdin);
        freopen("industry.out","w",stdout);
        std::ios::sync_with_stdio(0);
        cin.tie(0),cout.tie(0);
    }
    ~Code() {
        cout.flush();
        fclose(stdin);
        fclose(stdout);
    }
} code;
using vec=std::vector<int>;
const int N=1e5+11;
int n,q;
std::vector<int> G[N];
namespace T1 {
    int ctr;
    vec S(int s,int t,int o) {
        if(!o||s==t) return vec({s});
        if(s==ctr||t==ctr) return vec({s,t});
        return vec({s,ctr,t});
    }
    int f(int x,int y) {
        if(x==ctr) return 1+(y!=ctr);
        return x==y?1:(y==ctr?2:3);
    }
    void slv() {
        for(int i=1;i<=n;i++)
            if(G[i].size()==n-1) { ctr=i; break; }
        cin>>q;
        while(q--) {
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            vec X=S(s,t,ox),Y=S(t,s,oy);
            // for(auto x:X) db("%d ",x);
            // db("\n");
            // for(auto x:Y) db("%d ",x);
            // db("\n");
            int rs=0;
            for(auto x:X) for(auto y:Y)
                if(f(x,y)<=r) rs++;
            cout<<rs<<'\n';
        }
    }
}
namespace T2 {
    int st[30][N],dep[N];
    void dfs(int u,int from) {
        st[0][u]=from;
        for(int i=1;i<=17;i++)
            st[i][u]=st[i-1][st[i-1][u]];
        for(auto v:G[u]) if(v!=from)
            dep[v]=dep[u]+1,dfs(v,u);
    }
    int LCA(int u,int v) {
        if(dep[u]<dep[v]) std::swap(u,v);
        for(int i=17;i>=0;i--)
            if(dep[u]-dep[v]>=(1<<i))
                u=st[i][u];
        if(u==v) return u;
        for(int i=17;i>=0;i--)
            if(st[i][u]!=st[i][v])
                u=st[i][u],v=st[i][v];
        return st[0][u];
    }
    int dis(int u,int v) { return dep[u]+dep[v]-(dep[LCA(u,v)]<<1); }
    void slv() {
        dfs(1,0);
        cin>>q;
        while(q--) {
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy) cout<<dis(s,t)+1<<'\n';
            else if(ox||oy) cout<<"1\n";
            else cout<<"0\n"; 
        }
    }
}
int main() {
    int tid; cin>>tid;
    cin>>n;
    for(int i=1;i<n;i++) {
        int u,v; cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if(tid==1) T1::slv();
    else if(tid==2) T2::slv();
    return 0;
}