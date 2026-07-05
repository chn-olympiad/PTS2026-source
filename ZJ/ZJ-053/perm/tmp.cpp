#include "perm.h"
#include <algorithm>
#include <cstdio>
using namespace std;

using vi = vector<int>;

int Tid, n;

void init(int c, int t) {
    ((void)t);
    Tid = c;
}

int v[15][15];
bool s[15];

vi perm(int n) {
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j)
            v[i][j] = query(i, j);
    vi a(n);
    for (int i = 0; i < n; ++i) {
        a[i] = i;
    }
    do {
        bool flag = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= n; ++j) {
                s[j] = 0;
            }
            int mex = 0;
            for (int j = i; j < n; ++j) {
                s[a[j]] = 1;
                while (s[mex]) ++mex;
                if (mex != v[i][j]) {
                    flag = false;
                    break;
                }
            }
            if (!flag) {
                break;
            }
        }
        if (flag) {
            for (int x : a)
                printf("%d ", x);
            puts("");
        }
    } while (next_permutation(a.begin(), a.end()));
    return vi(n);
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming grader.cpp tmp.cpp -o tmp
