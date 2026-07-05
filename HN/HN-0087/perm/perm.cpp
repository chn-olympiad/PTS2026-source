#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> a; queue<int> q;
vector<int> perm(int n) {
    if (n == 1) return vector<int>{0};
    a.resize(n); while (!q.empty()) q.pop();
    int l = 0, r = n - 1, x = query(l + 1, r), y = query(l, r - 1), lst = n;
    a[l] = x, a[r] = y;
    while (l + 1 < r)
    {
        if (x > y)
        {
            for (int i = x + 1; i < lst; ++ i) q.push(i);
            ++ l, lst = x;
            while (l < r && (x = query(l + 1, r)) == lst) a[l] = q.front(), q.pop(), ++ l;
            if (l < r) a[l] = x;
        }
        else
        {
            for (int i = y + 1; i < lst; ++ i) q.push(i);
            -- r, lst = y;
            while (l < r && (y = query(l, r - 1)) == lst) a[r] = q.front(), q.pop(), -- r;
            if (l < r) a[r] = y;
        }
    }
    return a;
}
