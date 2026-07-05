#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;
typedef unsigned long long ull;
mt19937_64 rnd((random_device())());

void init(int c,int t) {
}

struct Bitset {
    std::vector<uint64_t> b;
    void clear(int n) {
        b.clear();
        b.resize((n + 63) >> 6);
    }
    Bitset(int n) {b.resize((n + 63) >> 6);}
    void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
    void flip(int x) {b[x >> 6] ^= 1ull << (x & 63);}
    void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
    int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void operator^=(const Bitset &B) {
        for (size_t i = 0; i < b.size() && i<B.b.size(); i++)
            b[i] ^= B.b[i];
    }
    int count() {
        int r = 0;
        for (size_t i = 0; i < b.size(); i++)
            r += __builtin_popcountll(b[i]);
        return r;
    }
};

Bitset shift(Bitset x,int y,int sz) {
    int c=y/64,md=y&63;
    Bitset z(sz);
    for(int i=0;i<x.b.size() && i+c<z.b.size();i++) {
        z.b[i+c]^=x.b[i]<<md;
        if(md && i+c+1<z.b.size()) z.b[i+c+1]^=x.b[i]>>64-md;
    }
    return z;
}

int id[N][N],tot;
ull h[N];
set<ull> vis;
vector<vector<int> > vecs;

void insvec(vector<int> arr) {
    ull xr=0;
    for(int i:arr) xr^=h[i];
    if(vis.find(xr)!=vis.end()) return ;
    vis.insert(xr);
    vecs.push_back(arr);
}

void inssq(vector<int> a,int n,int k) {
    vector<int> arr={0,0};
    assert(a.size()==4);
    for(int i=1;i<=n && arr.size()<k;i++) {
        bool flag=1;
        for(int j:a) flag&=i!=j;
        if(!flag) continue;
        arr.push_back(i);
    }
    for(int i=0;i<=2;i+=2) {
        arr[0]=a[i];
        arr[1]=a[i^1];
        insvec(arr);
        arr[1]=a[i^3];
        insvec(arr);
    }
}

vector<pair<Bitset,Bitset> > lb;

void ins(Bitset bs,Bitset val) {
    for(int i=tot;i>=1;i--) {
        if(bs.ask(i-1)) {
            if(lb[i-1].first.ask(i-1)) {
                bs^=lb[i-1].first,val^=lb[i-1].second;
            }
            else {
                lb[i-1]={bs,val};
                return ;
            }
        }
    }
}

Bitset getbs(vector<int> arr,int n) {
    Bitset bs(n-1);
    vector<bool> vis(n);
    for(int i:arr) {
        if(i>1) bs.set(i-2);
        vis[i-1]=1;
    }
    Bitset res(tot);
    for(int i=1;i<=n;i++) if(vis[i-1]) {
        if(i>1) bs.reset(i-2);
        res^=shift(bs,id[i][i+1]-i,tot);
    }
    return res;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    tot=0;
    for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) id[i][j]=++tot;
    Bitset bs(tot);
    for(int i=0;i<m;i++) {
        if(u[i]>v[i]) swap(u[i],v[i]);
        bs.set(id[u[i]][v[i]]-1);
    }
    int ans=tot;
    if(k%4==0) {
        if(tot-m&1) bs.flip(0),ans--;
    }
    else if(k%4==1) {
        static int deg[N];
        for(int i=1;i<=n;i++) deg[i]=n-1;
        for(int i=0;i<m;i++) deg[u[i]]--,deg[v[i]]--;
        vector<int> arr;
        for(int i=1;i<=n;i++) if(deg[i]&1) arr.push_back(i);
        for(int i=1;i<arr.size();i+=2) bs.flip(id[arr[i-1]][arr[i]]-1),ans--,m++;
        if(tot-m&1) {
            if(!arr.size()) bs.flip(id[1][2]-1),bs.flip(id[2][3]-1),bs.flip(id[1][3]-1),ans-=3;
            else {
                int x=1;
                while(x==arr[0] || x==arr[1]) x++;
                bs.flip(id[arr[0]][arr[1]]-1);
                bs.flip(id[min(x,arr[0])][max(x,arr[0])]-1);
                bs.flip(id[min(x,arr[1])][max(x,arr[1])]-1);
                ans--;
            }
        }
    }
    else if(k%4==3) {
        static int deg[N];
        for(int i=1;i<=n;i++) deg[i]=n-1;
        for(int i=0;i<m;i++) deg[u[i]]--,deg[v[i]]--;
        vector<int> arr;
        for(int i=1;i<=n;i++) if(deg[i]&1) arr.push_back(i);
        for(int i=1;i<arr.size();i+=2) bs.flip(id[arr[i-1]][arr[i]]-1),ans--;
    }
    report(ans);
    if(k==2) {
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!bs.ask(id[i][j]-1)) {
            invert({i,j});
        }
        return ;
    }
    if(k==3) {
        for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(!bs.ask(id[i][j]-1)) {
            invert({1,i,j});
        }
        return ;
    }
    if(n>70) return ;
    for(int i=1;i<=n;i++) h[i]=rnd();
    vecs.clear(),vis.clear();
    for(int i=k;i<=n;i++) {
        vector<int> arr;
        for(int j=i-k+1;j<=i;j++) arr.push_back(j);
        insvec(arr);
    }
    for(int i=k+1;i<=n;i++) {
        vector<int> arr;
        for(int j=1;j<k;j++) arr.push_back(j);
        arr.push_back(i);
        insvec(arr);
    }
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) {
        int x=i+1,y=j+1;
        while(x==j || x==y) x++;
        while(y==i || y==x) y++;
        if(x<=n && y<=n) inssq({i,j,x,y},n,k);
    }
    // cerr<<tot<<' '<<vecs.size()<<endl;
    lb.clear(),lb.resize(tot,make_pair(Bitset(tot),Bitset(vecs.size())));
    for(int i=0;i<vecs.size();i++) {
        Bitset res(vecs.size());
        res.set(i);
        ins(getbs(vecs[i],n),res);
    }
    // for(int i=1;i<=tot;i++) if(lb[i-1].first.ask(i-1)) {
    //     for(int j=i-1;j>=1;j--) if(lb[i-1].first.ask(j-1) && lb[j-1].first.ask(j-1)) {
    //         lb[i-1].first^=lb[j-1].first,lb[i-1].second^=lb[j-1].second;
    //     }
    // }
    int rk=0;
    for(int i=tot;i>=1;i--) if(lb[i-1].first.ask(i-1)) rk++;
    // printf("%d %d:%d %d\n",n,k,tot,rk);
    // cerr<<n<<' '<<k<<':'<<tot<<' '<<rk<<endl;
    Bitset res(vecs.size());
        // for(int j=0;j<tot;j++) printf("%d ",bs.ask(j));printf("\n");
        // for(int j=0;j<vecs.size();j++) printf("%d ",res.ask(j));printf("\n");
    for(int i=tot;i>=1;i--) {
        // printf("%d:\n",i);
        // for(int j=0;j<tot;j++) printf("%d ",lb[i-1].first.ask(j));printf("\n");
        // for(int j=0;j<vecs.size();j++) printf("%d ",lb[i-1].second.ask(j));printf("\n");
        if(!bs.ask(i-1)) {
            if(lb[i-1].first.ask(i-1)) {
                bs^=lb[i-1].first;
                res^=lb[i-1].second;
            }
        }
    }
        // for(int j=0;j<tot;j++) printf("%d ",bs.ask(j));printf("\n");
        // for(int j=0;j<vecs.size();j++) printf("%d ",res.ask(j));printf("\n");
    for(int i=0;i<vecs.size();i++) if(res.ask(i)) invert(vecs[i]);
}
/*
namespace grader {
    int n, k, p, m, c;
    struct Bitset {
        std::vector<uint64_t> b;
        Bitset(int n) {b.resize((n + 63) >> 6);}
        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
        void operator^=(const Bitset &B) {
            for (size_t i = 0; i < b.size(); i++)
                b[i] ^= B.b[i];
        }
        int count() {
            int r = 0;
            for (size_t i = 0; i < b.size(); i++)
                r += __builtin_popcountll(b[i]);
            return r;
        }
    };
    std::vector<Bitset> B;
    void ensure(bool expr) {
        if (!expr) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
    }
    void init() {
        m = 0;
        c = -1;
        B.assign(n, n);
    }
    void add(int u, int v) {
        B[--u].set(--v);
    }
    void report(int c) {
        ensure(grader::c == -1);
        ensure(0 <= c and c <= n * (n - 1) / 2);
        grader::c = c;
    }
    void invert(const std::vector<int> &s) {
        ensure(c != -1);
        ensure(static_cast<int>(s.size()) == k);
        ensure(m < p);
        m++;
        Bitset F(n);
        for (int i = 0; i < k; i++) {
            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
            F.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (F.ask(i)) {
                F.reset(i);
                B[i] ^= F;
            }
    }
    void output() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        std::cout << c << ' ' << (r == c) << std::endl;
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
    grader::invert(s);
}

signed main() {
    // starmap(7,0,5,0,{},{});
    // return 0;
    // for(int i=4;i<=20;i++) for(int j=2;j<=i-2;j++) {
    //     starmap(i,0,j,0,{},{});
    // }
    // return 0;
    int c, t;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n, m, k, p;
        std::cin >> n >> m >> k >> p;
        grader::n = n;
        grader::k = k;
        grader::p = p;
        std::vector<int> u(m), v(m);
        grader::init();
        for (int j = 0; j < m; j++)
            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
        starmap(n, m, k, p, u, v);
        grader::output();
    }
    return 0;
}
*/