#include "starmap.h"

#include <bits/stdc++.h>

extern void report(int c);
extern void invert(std::vector<int> s);

namespace zj049 {
    using namespace std;

    int c;
    int n, m, k, p;
    vector<int> u, v;

    namespace S1 {
        void sol(){
            report(n * (n - 1) / 2);
        }
    }

    void starmap(){
        return S1::sol();
    }

}

void init(int c, int t) {
    zj049::c = c;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    zj049::n = n;
    zj049::m = m;
    zj049::k = k;
    zj049::p = p;
    zj049::u = std::move(u);
    zj049::v = std::move(v);
    zj049::starmap();
}
