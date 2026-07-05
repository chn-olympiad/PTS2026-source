#include "perm.h"
#include <algorithm>
#include <cstdio>
#include <unordered_map>
using namespace std;

using vi = vector<int>;

int Tid, n;

void init(int c, int t) {
    ((void)t);
    Tid = c;
}

namespace sub1 {

bool check() {
    return Tid ? Tid <= 3 : n <= 10;
}

int v[15][15];
bool s[15];

vi solve() {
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
            return a;
        }
    } while (next_permutation(a.begin(), a.end()));
    return a;
}

}

namespace sub2 {

bool check() {
    return Tid ? 9 <= Tid && Tid <= 10 : query(0, 0) == 1;
}

const int N = 3e4 + 10;

int v[N];
bool vis[N];

vi solve() {
    for (int i = 1; i < n - 1; ++i) {
        v[i] = query(0, i);
    }
    for (int i = 0; i < n; ++i) {
        vis[i] = false;
    }
    vi a(n);
    a[0] = 0;
    vis[0] = true;
    int mi = n;
    for (int i = n - 1; i; --i) {
        int x = v[i - 1];
        if (x < mi) {
            a[i] = x;
            mi = x;
            vis[x] = true;
        }
    }
    for (int i = 1, j = 0; i < n; ++i)
        if (!a[i]) {
            while (vis[j]) ++j;
            a[i] = j++;
        }
    // for (int x : a)
    //     printf("%d ", x);
    // puts("");
    return a;
}

}

namespace sub3 {

bool check() {
    if (Tid) return 11 <= Tid && Tid <= 12;
    fprintf(stderr, "running sub3\n");
    return true;
}

const int N = 3e4 + 10;
bool vis[N];

vi solve() {
    vi a(n);
    for (int i = 0; i < n; ++i) {
        vis[i] = false;
    }
    for (int i = 0; i < n - 1; ++i) {
        int x = query(i + 1, n - 1);
        a[i] = x;
        vis[x] = true;
        if (x == 0) {
            i++;
            for (int j = 0; i < n; ++i) {
                while (vis[j]) j++;
                a[i] = j++;
            }
            return a;
        }
    }
    a[n - 1] = 0;
    return a;
}

}

#if 0

namespace test {

const int N = 3e4 + 10;
bool vis[N];
int mi[N], tp[N];

void big(int l, int r, int x) {
    for (int i = 0; i < l; ++i)
        mi[i] = max(mi[i], x);
    for (int i = r + 1; i < n; ++i)
        mi[i] = max(mi[i], x);
}

vi solve() {
    int pos0 = -1;
    for (int i = 0; i < n; ++i)
        if (query(0, i) != 0) {
            pos0 = i;
            break;
        }
    for (int i = 0; i < n; ++i) {
        mi[i] = 0;
        vis[i] = false;
    }
    vi a(n);
    a[pos0] = 0;
    vis[0] = true;

    // int last = 1, l = pos0, r = pos0;
    // bool dir = 1, cbg = 0;
    // while (l > 0 || r < n - 1) {
    //     printf("(%d, %d) dir=%d\n", l, r, +dir);
    //     if (dir) {
    //         if (r + 1 < n) {
    //             int x = query(l, r + 1);
    //             // big(l, r + 1, x);
    //             if (x != last) {
    //                 ++r;
    //                 a[r] = last;
    //                 printf("sure a[%d]=%d\n", r, last);
    //                 vis[last] = true;
    //                 last = x;
    //                 while (l < pos0 && a[l] == 0)
    //                     ++l, last = query(l, r);//, big(l, r, last);
    //             } else if (cbg) {
    //                 ++r;
    //                 cbg = 0;
    //                 last = x;
    //             } else {
    //                 dir = 0;
    //                 cbg = 1;
    //             }
    //         } else {
    //             dir = 0;
    //             cbg = 1;
    //             continue;
    //         }
    //     } else {
    //         if (l > 0) {
    //             int x = query(l - 1, r);
    //             // big(l - 1, r, x);
    //             if (x != last) {
    //                 --l;
    //                 a[l] = last;
    //                 printf("sure a[%d]=%d\n", l, last);
    //                 vis[last] = true;
    //                 last = x;
    //                 while (r > pos0 && a[r] == 0)
    //                     --r, last = query(l, r);//, big(l, r, last);
    //             } else if (cbg) {
    //                 --l;
    //                 cbg = 0;
    //                 last = x;
    //             } else {
    //                 dir = 1;
    //                 cbg = 1;
    //             }
    //         } else {
    //             dir = 1;
    //             cbg = 1;
    //             continue;
    //         }
    //     }
    // }
    // for (int i = 0; i < n; ++i)
    //     if (i != pos0 && a[i]) {
    //         if (i < pos0) big(i, pos0, query(i, pos0));
    //         else          big(pos0, i, query(pos0, i));
    //     }


    int last = 1, l = pos0, r = pos0;
    while (l > 0 || r < n - 1) {
        if (query(l, n - 1) != last) {
            for (int i = r + 1; i < n; ++i) {
                int x = query(l, i);
                if (x != last) {
                    big(l, i, x);
                    a[i] = last;
                    vis[last] = true;
                    last = x;
                    r = i;
                    break;
                }
            }
            continue;
        }
        if (query(0, r) != last) {
            for (int i = l - 1; i >= 0; --i) {
                int x = query(i, r);
                if (x != last) {
                    big(i, r, x);
                    a[i] = last;
                    vis[last] = true;
                    last = x;
                    l = i;
                    break;
                }
            }
            continue;
        }
        throw;
    }

    for (int i = 0; i < n; ++i) {
        if (i == pos0 || a[i])
            printf("%d ", a[i]);
        else if (mi[i])
            printf("(%d) ", mi[i]);
        else
            printf("? ");
    }
    puts("");
    int top = 0;
    for (int i = 0; i < n; ++i) {
        if (i == pos0 || a[i]) continue;
        tp[++top] = i;
    }
    sort(tp + 1, tp + top + 1, [] (int x, int y) {
        return mi[x] < mi[y];
    });
    for (int p = 1, j = 0; p <= top; ++p) {
        int i = tp[p];
        while (vis[j]) j++;
        a[i] = j++;
    }
    for (int x : a)
        printf("%d ", x);
    puts("");
    return a;
}

/*
0 1
6
3 5 1 4 2 0
*/

}

#endif

namespace yzh {

const int N = 3e4 + 10;
bool vis[N];
int pmi[N], smi[N], mi[N], tp[N];

inline void big(int l, int r, int x) {
    smi[l - 1] = max(smi[l - 1], x);
    pmi[r + 1] = max(pmi[r + 1], x);
    // for (int i = 0; i < l; ++i)
    //     mi[i] = max(mi[i], x);
    // for (int i = r + 1; i < n; ++i)
    //     mi[i] = max(mi[i], x);
}

unordered_map<long long, int> mp;

int qry(int l, int r) {
    long long x = l * n + r;
    if (mp.count(x)) return mp[x];
    return mp[x] = query(l, r);
}

vi solve() {
    mp.clear();
    int pos0 = -1;
    {
        int l = 0, r = n - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (qry(0, mid) != 0) {
                pos0 = mid, r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        pmi[i] = smi[i] = 0;
        vis[i] = false;
    }
    vi a(n);
    a[pos0] = 0;
    vis[0] = true;

    int last = 1, l = pos0, r = pos0;
    while (l > 0 && r < n - 1) {
        if (qry(l, n - 1) != last) {
            for (int i = r + 1; i < n; ++i) {
                int x = qry(l, i);
                if (x != last) {
                    big(l, i, x);
                    a[i] = last;
                    vis[last] = true;
                    last = x;
                    r = i;
                    break;
                }
            }
        } else {
            for (int i = l - 1; i >= 0; --i) {
                int x = qry(i, r);
                if (x != last) {
                    big(i, r, x);
                    a[i] = last;
                    vis[last] = true;
                    last = x;
                    l = i;
                    break;
                }
            }
        }
    }
    while (r < n - 1) {  // l == 0
        for (int i = r + 1; i < n; ++i) {
            int x = qry(l, i);
            if (x != last) {
                big(l, i, x);
                a[i] = last;
                vis[last] = true;
                last = x;
                r = i;
                break;
            }
        }
    }
    while (l > 0) { // r == n - 1
        for (int i = l - 1; i >= 0; --i) {
            int x = qry(i, r);
            if (x != last) {
                big(i, r, x);
                a[i] = last;
                vis[last] = true;
                last = x;
                l = i;
                break;
            }
        }
    }

    for (int i = 1; i < n; ++i) pmi[i] = max(pmi[i], pmi[i - 1]);
    for (int i = n - 2; ~i; --i) smi[i] = max(smi[i], smi[i + 1]);
    for (int i = 0; i < n; ++i) mi[i] = max(pmi[i], smi[i]);

    // for (int i = 0; i < n; ++i) {
    //     if (i == pos0 || a[i])
    //         printf("%d ", a[i]);
    //     else if (mi[i])
    //         printf("(%d) ", mi[i]);
    //     else
    //         printf("? ");
    // }
    // puts("");
    int top = 0;
    for (int i = 0; i < n; ++i) {
        if (i == pos0 || a[i]) continue;
        tp[++top] = i;
    }
    sort(tp + 1, tp + top + 1, [] (int x, int y) {
        return mi[x] < mi[y];
    });
    for (int p = 1, j = 0; p <= top; ++p) {
        int i = tp[p];
        while (vis[j]) j++;
        a[i] = j++;
    }
    // for (int x : a)
    //     printf("%d ", x);
    // puts("");
    return a;
}

}

vi perm(int n) {
    ::n = n;
#ifndef XuYueming
    if (sub1::check()) return sub1::solve();
    if (sub2::check()) return sub2::solve();
    if (sub3::check()) return sub3::solve();
#endif
    return yzh::solve();
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming grader.cpp perm.cpp -o perm
