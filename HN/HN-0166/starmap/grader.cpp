#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
const int N=(1<<18);
int a[505][505],sz[1<<18];
void init(int c,int t){
    rep(i,1,N-1)sz[i]=sz[i-(i&(-i))]+1;
}
void Newedge(int x,int y){
    if(x>y)swap(x,y);
    a[x][y]=1;
}
int Calc(int u,int n,int res=0){
    rep(i,1,n)
        if(u&(1<<i-1))
            rep(j,i+1,n)
                if(u&(1<<j-1))
                    if(a[i][j])--res;
                    else ++res;
    return res;
}
vector<int> caozuo(int u,int n){
    vector<int>t;
    rep(i,1,n)
        if(u&(1<<i-1)){
            t.push_back(i);
            rep(j,i+1,n)
                if(u&(1<<j-1))
                    a[i][j]^=1;
        }
    return t;
}
vector<int>s[N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    int ans=m;int num=0;
    rep(i,1,n)rep(j,1,n)a[i][j]=0;
    rep(i,0,m-1) Newedge(u[i],v[i]);
    for(int i=1;i<=p;i++) {
        int maxn=0,mxs=-10000;
        rep(S,0,(1<<n)-1){
            if(sz[S]==k){
                int c=Calc(S,n);
                if(c>mxs){
                    mxs=c,maxn=S;
                }
            }
        }
        if(mxs>0){
            ans+=mxs;
            s[++num]=caozuo(maxn,n);
            cout<<mxs;
        cout<<"S:";
        for(int j:s[num])cout<<j<<',';
        cout<<'\n';
        }else break;
    }
    report(ans);
    cout<<num<<'\n';
    rep(i,1,num){
    }
    rep(i,1,num)invert(s[i]);
}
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
