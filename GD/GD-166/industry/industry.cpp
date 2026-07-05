#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define FRR(file) freopen(file,"r",stdin)
#define FRW(file) freopen(file,"w",stdout)
#define TIMESTAMP cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC<<"s"<<endl;
#define _rep(i,a,b) for (int i=(a);i<=(b);++i)
#define _rrep(i,a,b) for (int i=(a);i>=(b);--i)
#define _reps(i,a,b,c) for (int i=(a);i<=(b);c)
#define _rreps(i,a,b,c) for (int i=(a);i>=(b);c)
#define _graph(i,u) for (int i=h[u];~i;i=ne[i])
#define _iter(it,a) for (auto it=(a).begin();it!=(a).end();++it)
#define _riter(it,a) for (auto it=(a).rbegin();it!=(a).rend();++it)
#define i32 signed
#define u32 unsigned
#define i64 long long
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=100005;
const int M=200005;
const int K=20;

int c;
int n,m;
int e[M],ne[M],h[N],tot;

void add(int a,int b) {
    e[tot]=b,ne[tot]=h[a],h[a]=tot++;
}

namespace SOLVE1 {
    int deg[N];

    void solve() {
        _rep(u,1,n) _graph(i,u) deg[u]++,deg[e[i]]++;
        _rep(u,1,n) deg[u]>>=1;
        scanf("%d",&m);
        while (m--) {
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            if (s==t) puts("1");
            else if (n==2) {
                if (!ox && !oy) {
                    if (r==1) puts("0");
                    else puts("1");
                } else if (ox && oy) {
                    if (r==1) puts("2");
                    else puts("4");
                } else {
                    if (r==1) puts("1");
                    else puts("2");
                }
            } else {
                if (deg[s]==1 && deg[t]==1) {
                    if (!ox && !oy) {
                        if (r<=2) puts("0");
                        else puts("1");
                    } else if (ox && oy) {
                        if (r==1) puts("3");
                        else if (r==2) puts("7");
                        else puts("9");
                    } else {
                        if (r==1) puts("1");
                        else if (r==2) puts("2");
                        else puts("3");
                    }
                } else if (deg[s]!=1 && deg[t]!=1) {
                    puts("1");
                } else {
                    if (!ox && !oy) {
                        if (r==1) puts("0");
                        else puts("1");
                    } else if (ox && oy) {
                        if (r==1) puts("2");
                        else puts("4");
                    } else {
                        if (r==1) puts("1");
                        else puts("2");
                    }
                }
            }
        }
    }
}

namespace SOLVE2 {
    int dep[N];
    int f[N][K];

    void dfs(int u,int fa,int d) {
        dep[u]=d;
        _graph(i,u) {
            if (e[i]==fa) continue;
            f[e[i]][0]=u;
            _rep(j,1,K-1) f[e[i]][j]=f[f[e[i]][j-1]][j-1];
            dfs(e[i],u,d+1);
        }
    }

    int lca(int a,int b) {
        if (a==b) return a;
        if (dep[a]<dep[b]) swap(a,b);
        _rrep(i,K-1,0) if (dep[f[a][i]]>=dep[b]) a=f[a][i];
        if (a==b) return a;
        _rrep(i,K-1,0) if (f[a][i]!=f[b][i]) a=f[a][i],b=f[b][i];
        return f[a][0];
    }

    void solve() {
        scanf("%d",&m);
        dfs(1,0,1);
        while (m--) {
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            if (s==t) puts("1");
            else if (!ox && !oy) puts("0");
            else if (ox && oy) {
                int g=lca(s,t);
                printf("%d\n",dep[s]-dep[g]+1+dep[t]-dep[g]);
            } else puts("1");
        }
    }
}

namespace SOLVE3 {
    int f[2005][2005];
    vector<pair<map<int,int>,int>> vec;
    map<int,int> mp[N];

    bool operator < (const map<int,int>& a,const map<int,int>& b) {
        if (a.empty() && b.empty()) return 0;
        if (a.empty()) return 1;
        if (b.empty()) return 0;
        auto i=a.rbegin(),j=b.rbegin();
        while (i!=a.rend() && j!=b.rend()) {
            if ((*i).first<(*j).first) return 1;
            else if ((*i).first>(*j).first) return 0;
            else if ((*i).second<(*j).second) return 1;
            else if ((*i).second>(*j).second) return 0;
            ++i,++j;
        }
        if (i==a.rend() && j!=b.rend()) return 1;
        return 0;
    }

    bool operator == (const map<int,int>& a,const map<int,int>& b) {
        if (a.size()!=b.size()) return 0;
        auto i=a.rbegin(),j=b.rbegin();
        while (i!=a.rend() && j!=b.rend()) {
            if ((*i).first!=(*j).first) return 0;
            else if ((*i).second!=(*j).second) return 0;
            ++i,++j;
        }
        return 1;
    }

    bool operator > (const map<int,int>& a,const map<int,int>& b) {
        return !(a<b) && !(a==b);
    }

    void dfs(int u,int fa,int d) {
        _graph(i,u) {
            if (e[i]==fa) continue;
            dfs(e[i],u,d+1);
            _iter(it,mp[e[i]]) mp[u].emplace(*it);
            mp[u][d+1]++;
        }
        vec.emplace_back(pair<map<int,int>,int>{mp[u],u});
    }

    void solve() {
        _rep(x,1,n) {
            // cerr<<"x: "<<x<<" / "<<n<<endl;
            vec.clear();
            _rep(i,1,n) mp[i].clear();
            dfs(x,0,1);
            sort(vec.begin(),vec.end(),[&](const pair<map<int,int>,int>& a,const pair<map<int,int>,int>& b) {
                return a.first<b.first;
            });
            reverse(vec.begin(),vec.end());
            f[x][vec[0].second]=1;
            _rep(i,1,(int)vec.size()-1) {
                // cerr<<"i: "<<i<<" / "<<(int)vec.size()-1<<endl;
                // cerr<<"test: "<<vec[i].second<<endl;
                if (vec[i].first==vec[i-1].first) f[x][vec[i].second]=f[x][vec[i-1].second];
                else f[x][vec[i].second]=i+1;
            }
            // if (x==1) {
            //     cerr<<"rank: ";
            //     _rep(i,0,n-1) {
            //         cerr<<vec[i].second<<" ";
            //     }
            //     cerr<<endl;
            //     _rep(i,0,n-1) {
            //         cerr<<"test "<<vec[i].second<<": ";
            //         _iter(it,vec[i].first) cerr<<it->first<<"="<<it->second<<" ";
            //         cerr<<endl;
            //     }
            // }
        }
        scanf("%d",&m);
        while (m--) {
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            if (f[s][t]<=r) puts("1");
            else puts("0");
        }
    }
}

namespace SOLVE4 {
    struct node {
        vector<node> vec;
        friend bool operator < (const node& a,const node& b) {
            if (a.vec.empty() && b.vec.empty()) return false;
            if (a.vec.empty()) return true;
            if (b.vec.empty()) return false;
            _rep(i,0,(int)min(a.vec.size(),b.vec.size())-1) {
                if (a.vec[i]<b.vec[i]) return true;
                if (a.vec[i]>b.vec[i]) return false;
            }
            if (a.vec.size()<b.vec.size()) return true;
            return false;
        }
        friend bool operator == (const node& a,const node& b) {
            if (a.vec.size()!=b.vec.size()) return false;
            _rep(i,0,(int)a.vec.size()-1) {
                if (!(a.vec[i]==b.vec[i])) return false;
            }
            return true;
        }
        friend bool operator > (const node& a,const node& b) {
            return (!(a<b)) && (!(a==b));
        }
    } arr[N];

    struct dat {
        node a;
        int i;
        friend bool operator < (const dat& a,const dat& b) {
            return a.a<b.a;
        }
    } g[N];

    void dfs(int u,int fa) {
        arr[u].vec.clear();
        _graph(i,u) {
            if (e[i]==fa) continue;
            dfs(e[i],u);
            arr[u].vec.emplace_back(arr[e[i]]);
        }
        sort(arr[u].vec.begin(),arr[u].vec.end());
        reverse(arr[u].vec.begin(),arr[u].vec.end());
        g[u]={arr[u],u};
    }

    int f[2005][2005];

    void solve() {
        _rep(x,1,n) {
            dfs(x,0);
            sort(g+1,g+1+n);
            reverse(g+1,g+1+n);
            f[x][g[1].i]=1;
            // if (x==1) {
            //     cerr<<"g: ";
            //     _rep(i,1,n) cerr<<g[i].i<<" ";
            //     cerr<<endl;
            // }
            _rep(i,2,n) {
                if (g[i].a==g[i-1].a) f[x][g[i].i]=f[x][g[i-1].i];
                else f[x][g[i].i]=i;
            }
        }
        scanf("%d",&m);
        while (m--) {
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            if (f[s][t]<=r) puts("1");
            else puts("0");
        }
    }
}

int main() {
    FRR("industry.in");
    FRW("industry.out");
    // FRR("industry11.in");
    // FRW("my.out");
    memset(h,-1,sizeof(h));
    scanf("%d",&c);
    scanf("%d",&n);
    _rep(i,1,n-1) {
        int a,b;
        scanf("%d %d",&a,&b);
        add(a,b),add(b,a);
    }
    if (c==1) {
        SOLVE1::solve();
        return 0;
    } else if (c==2) {
        SOLVE2::solve();
        return 0;
    } else if (5<=c && c<=6) {
        SOLVE4::solve();
        return 0;
    } else {
        SOLVE4::solve();
        return 0;
    }
    scanf("%d",&m);
    while (m--) {
        ;
    }
}