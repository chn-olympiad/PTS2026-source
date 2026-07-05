#include "starmap.h"
#include <bits/stdc++.h>
#define F(i,l,r) for(int i=l;i<=r;i++)
using namespace std;
int cc;
void init(int c,int t){cc=c;}
bool e[505][505];
void upd3(int x,int y){e[1][x]^=1,e[x][1]^=1;e[1][y]^=1,e[y][1]^=1;e[x][y]^=1,e[y][x]^=1;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
	memset(e,0,sizeof e);F(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	F(i,2,n)F(j,i+1,n)if(!e[i][j])upd3(i,j);
	int cnt=0;
	F(i,1,n)F(j,i+1,n)if(e[i][j])cnt++;
	report(cnt);
	
	memset(e,0,sizeof e);F(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	F(i,2,n)F(j,i+1,n)if(!e[i][j])invert(vector<int>{1,i,j});
}
/*
#include <bits/stdc++.h>
#include "starmap.h"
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
void report(int c) {grader::report(c);}
void invert(std::vector<int> s) {grader::invert(s);}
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
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
./starmap < starmap1.in
./starmap < starmap2.in
./starmap < starmap3.in
./starmap < starmap4.in
./starmap < starmap5.in
./starmap < starmap6.in
./starmap < starmap7.in
./starmap < starmap8.in
*/
