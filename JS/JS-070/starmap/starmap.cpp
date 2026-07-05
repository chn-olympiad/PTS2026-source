#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define F(i, a, b) for (int i = (a); i <= (b); i ++ )
#define DF(i, a, b) for (int i = (a); i >= (b); i -- )
inline void chkmin(int& a, int b) { if (a > b) a = b; }
const int N = 510;
int d[N], n, m, k;
bitset<N> vis[N];
int ctt = 0, ttt = 0;
void init(int c, int t) {
    ctt = c, ttt = t;
}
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
void init() {
    // m = 0;
    B.clear();
    // c = -1;
    B.assign(n, n);
}
void add(int u, int v) {
    B[--u].set(--v);
}
void deal(const std::vector<int> &s) {
    //m++;
    Bitset FF(n);
    for (int i = 0; i < k; i++) {
        FF.set(s[i] - 1);
    }
    for (int i = 0; i < n; i++)
        if (FF.ask(i)) {
            FF.reset(i);
            B[i] ^= FF;
        }
}
int calc() { int res = 0; F(i, 0, n - 1) res += B[i].count(); return res; }
mt19937 rnd(time(nullptr));
pair<int, vector<int> > gen_op()
{
    vector<int> v;
    F(i, 1, n) v.push_back(i);
    shuffle(v.begin(), v.end(), rnd);
    vector<int> res;
    F(i, 0, k - 1) res.push_back(v[i]);
    //cout<<"found new operation: ";for(auto i:res)cout<<i<<" ";cout<<"\n";
    deal(res);
    int t = calc();
    //cout<<"the value of this operation is "<<t<<"\n";
    deal(res);
    return {t, res};
}
void starmap(int ntmp, int mtmp, int ktmp, int p, std::vector<int> u,
    std::vector<int> v) {
    n = ntmp, m = mtmp, k = ktmp;
    if (ctt > 2) {
        int tot = ntmp * (ntmp - 1) / 2;
        int kop = ktmp * (ktmp - 1) / 2;
        report(tot - (tot - mtmp) % kop);
        return;
    }
    init();
    F(i, 1, n) vis[i].reset();
    F(i, 0, m - 1)
    {
        int a = u[i], b = v[i]; add(a, b);
    }
    vector<vector<int> > total_res;
    int total_val = 0, mm = 3;
    while (mm -- ) {
            init(); F(i, 0, m - 1) add(u[i], v[i]);
    vector<vector<int> > lst;
    F(tries, 0, p - 1) {
        pair<int, vector<int> > best = {0, {}};
        int turns = 1000;
        while (turns -- ) {
            auto cur = gen_op();
            if (best.first < cur.first) best.first = cur.first, best.second = cur.second;
        }
        //cout<<"operate: ";for(auto i:best.second)cout<<i<<" ";cout<<"\n";
        // invert(best.second);
        lst.push_back(best.second);
        deal(best.second);
    } if (calc() > total_val) {total_val = calc(), total_res = lst; } }
    /*cout<<"here is the total decision:\n";
    for(auto i:total_res){
            cout<<"operate: ";for(auto j:i)cout<<j<<" ";cout<<"\n";
    }*/
    init();
    F(i, 0, m - 1) add(u[i], v[i]);
    for (auto i : total_res) deal(i);
    report(calc()); // cout<<"calc()="<<calc()<<"\n";
    for (auto i : total_res) invert(i);
}
