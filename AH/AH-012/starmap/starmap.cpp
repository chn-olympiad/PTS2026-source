//#include <bits/stdc++.h>
//#include "starmap.h"
//
//namespace grader {
//    int n, k, p, m, c;
//    struct Bitset {
//        std::vector<uint64_t> b;
//        Bitset(int n) {b.resize((n + 63) >> 6);}
//        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//        void operator^=(const Bitset &B) {
//            for (size_t i = 0; i < b.size(); i++)
//                b[i] ^= B.b[i];
//        }
//        int count() {
//            int r = 0;
//            for (size_t i = 0; i < b.size(); i++)
//                r += __builtin_popcountll(b[i]);
//            return r;
//        }
//    };
//    std::vector<Bitset> B;
//    void ensure(bool expr) {
//        if (!expr) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//    }
//    void init() {
//        m = 0;
//        c = -1;
//        B.assign(n, n);
//    }
//    void add(int u, int v) {
//        B[--u].set(--v);
//    }
//    void report(int c) {
//        ensure(grader::c == -1);
//        ensure(0 <= c and c <= n * (n - 1) / 2);
//        grader::c = c;
//    }
//    void invert(const std::vector<int> &s) {
//        ensure(c != -1);
//        ensure(static_cast<int>(s.size()) == k);
//        ensure(m < p);
//        m++;
//        Bitset F(n);
//        for (int i = 0; i < k; i++) {
//            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//            F.set(s[i] - 1);
//        }
//        for (int i = 0; i < n; i++)
//            if (F.ask(i)) {
//                F.reset(i);
//                B[i] ^= F;
//            }
//    }
//    void output() {
//        int r = 0;
//        for (int i = 0; i < n; i++)
//            r += B[i].count();
//        std::cout << c << ' ' << (r == c) << std::endl;
//    }
//}
//void report(int c) {
//    grader::report(c);
//}
//void invert(std::vector<int> s) {
//    grader::invert(s);
//}
//
//signed main() {
////    freopen("test.in","r",stdin);
//    freopen("starmap4.in","r",stdin);
//    int c, t;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n, m, k, p;
//        std::cin >> n >> m >> k >> p;
//        grader::n = n;
//        grader::k = k;
//        grader::p = p;
//        std::vector<int> u(m), v(m);
//        grader::init();
//        for (int j = 0; j < m; j++)
//            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//        starmap(n, m, k, p, u, v);
//        grader::output();
//    }
//    return 0;
//}
//
//








#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define up(i,a,b) for (int i=(a);i<=(b);i++)
#define down(i,a,b) for (int i=(a);i>=(b);i--)
using namespace std;
const int N=505;
int C;
void init(int c, int t) {
    C=c;
    return;
}

bitset<N> e[N];

namespace solve1{//k=3
    int tot;
    bitset<N> vis[N][N];
    void inv(int i,int j,int k){
        int res=3-e[i][j]-e[i][k]-e[k][j];
        if (res<=1){
            e[i][j]=e[j][i]=(e[i][j]^1);
            e[i][k]=e[k][i]=(e[i][k]^1);
            e[j][k]=e[k][j]=(e[j][k]^1);
            tot+=3-res-res;
            int a=k,b=i,c=j;
            if (b>c) swap(b,c);
            if (a>b) swap(a,b);
            if (b>c) swap(b,c);
            vis[a][b][c]=vis[a][b][c]^1;
        }
    }
    void solve(int n){
        tot=0;
        up(i,1,n) up(j,i+1,n) if (e[i][j]) tot++;
        up(i,1,n) up(j,1,n) e[i][j]=(e[i][j]^1);
        up(i,1,n) up(j,1,n) vis[i][j].reset();
        up(i,1,n) e[i][i]=0;
        bool flag=true;
        while (flag){
            flag=false;
            up(k,1,n){
                up(i,k+1,n){
                    bitset<N> res=(e[i]&e[k]);
                    res[i]=res[k]=0;
                    for (int j=res._Find_first();j<=n;j=res._Find_next(j)){
                        inv(i,j,k);
                        flag=true;
                    }
                    if (e[i][k]){
                        for (int j=e[k]._Find_first();j<=n;j=e[k]._Find_next(j)){
                            if (j==i) continue;
                            inv(i,j,k);
                            break;
                        }
                    }
                    if (e[i][k]){
                        for (int j=e[i]._Find_first();j<=n;j=e[i]._Find_next(j)){
                            if (j==k) continue;
                            inv(i,j,k);
                            break;
                        }
                    }
                }
            }
        }
        report(tot);
        up(i,1,n) up(j,i+1,n) up(k,j+1,n) if (vis[i][j][k]){
            invert(vector<int>{i,j,k});
        }
    }
}

void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    up(i,1,n) up(j,1,n) e[i][j]=0;
    up(i,0,m-1){
        int x=u[i],y=v[i];
        e[x][y]=e[y][x]=1;
    }
    if (C==5||C==6||C==7) solve1::solve(n);
    else{
        ll x=1ll*n*(n-1)/2;
        report(x);
    }
}
