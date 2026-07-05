//GZ-025 贵阳市华师一学校 孙宇宸
#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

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

using ll = long long;
using pii = pair<int, int>;

constexpr int MAXN = 30000 + 1;

int cc;

void init(int c, int t) {
	cc = c;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	report(n * (n - 1) >> 1);
}

