#include <bits/stdc++.h>
#include "perm.h"
#define ull unsigned long long
#define pii pair<int, int>
#define ll long long
#define pb push_back
#define fir first
#define sec second
using namespace std;

template<typename T> inline void write(T x, int f = -1) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[50], top(0);
    do Stack[++ top] = x % 10, x /= 10; while (x);
    while (top) putchar(Stack[top --] | 48);
    if (~ f) putchar(f ? '\n' : ' ');
}

const int N = 3e4 + 5;
int a[N], b[N], lst[N], ans[N];
bool f[N];

void init(int c, int t) { return ; }

vector<int> perm(int n) {
    fill(ans, ans + n, -1);
    fill(f, f + n, 0);

    a[0] = b[n - 1] = n;
    int p = -1;

    for (int i = 1; i < n; i ++) {
        a[i] = query(i, n - 1);
        if (a[i] != a[i - 1]) {
            ans[i - 1] = a[i], f[a[i]] = 1;
            if (! a[i]) { p = i - 1; break; }
        }
    }

    if (p < 0) p = n - 1, ans[p] = 0;

    for (int i = n - 2; i >= p; i --) {
        b[i] = query(0, i);
        if (b[i] != b[i + 1]) ans[i + 1] = b[i], f[b[i]] = 1;
    }

    for (int i = 0; i <= p; i ++) {
        if (ans[i] != -1) lst[i] = ans[i];
        else lst[i] = lst[i - 1];
    }

    for (int i = n - 1; i >= p; i --) {
        if (ans[i] != -1) lst[i] = ans[i];
        else lst[i] = lst[i + 1];
    }

    int x = 0, y = n - 1, val = n - 1;
    while (x < p && ans[x] != -1) x ++;
    while (y > p && ans[y] != -1) y --;
    while (val && f[val]) val --;

    while (val) {
        if (lst[x] > lst[y]) {
            ans[x] = val, x ++, val --;
            while (x < p && ans[x] != -1) x ++;
            while (val && f[val]) val --;
        } else {
            ans[y] = val, y --, val --;
            while (y > p && ans[y] != -1) y --;
            while (val && f[val]) val --;
        }
    }

    vector<int> res;
    for (int i = 0; i < n; i ++)
        res.pb(ans[i]);

    return res;
}