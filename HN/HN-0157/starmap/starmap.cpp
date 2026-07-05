#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

struct Bitset {
    vector<uint64_t> b;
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

vector<Bitset> B;

void init(int c, int t) {
    return;
}


void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    vector<vector<int>> ans;
    B.assign(n, n);
    srand(time(0));
    for(int i = 0; i < m; i++) {
        int x = u[i], y = v[i];
        B[--x].set(--y);
    }
    if(n > 18) {
        report(n * (n - 1) / 2);
        return;
    }
    int sum = m;
    for(int i = 1; i <= p; i++) {
        Bitset res(n);
        int mx = 0;
        for(int S = 0; S < (1 << n); S++) {
            if(__builtin_popcount(S) != k) continue;
            Bitset tmp(n);
            int x = 0;
            for(int i = 0; i < n; i++) {
                if(S >> i & 1) {
                    tmp.set(i);
                }
            }
            for(int i = 0; i < n; i++) {
                if(tmp.ask(i)) {
                    tmp.reset(i);
                    B[i] ^= tmp;
                    //cout << i << ' ';
                }
            }
            for(int i = 0; i < n; i++) x += B[i].count();
            for(int i = 0; i < n; i++) {
                if(S >> i & 1) {
                    tmp.set(i);
                }
            }
            if(x - sum > mx) {
                mx = x - sum;
                res = tmp;
            }
            for(int i = 0; i < n; i++) {
                if(tmp.ask(i)) {
                    tmp.reset(i);
                    B[i] ^= tmp;
                }
            }
        }
        sum += mx;
        vector<int> tmp;
        for(int i = 0; i < n; i++) {
            if(res.ask(i)) tmp.push_back(i + 1);
        }
        if(!tmp.size()) break;
        ans.push_back(tmp);
        for(int i = 0; i < n; i++) {
            if(res.ask(i)) {
                res.reset(i);
                B[i] ^= res;
            }
        }
    }
    report(sum);
    for(auto vec : ans) {
        if(vec.size() == k) invert(vec);
    }
}

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

/*
0 1
4 2 2 20
1 2
2 3
*/
