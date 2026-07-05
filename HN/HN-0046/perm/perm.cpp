#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn = 30005;
int n;
int a[maxn], f[maxn], g[maxn], p[maxn], v[maxn];
bool cmp(int x, int y) {return v[x] < v[y];}
void init(int c, int t) {
    return;
}
vector<int> perm(int N) {
    n = N;
    for (int i = 0; i < n; i++) a[i] = f[i] = g[i] = p[i] = -1, v[i] = n;
    int l = -1, r = n - 1;
    r = 0;
    for (int i = n - 2; i >= 0; i--)
        if ((g[i] = query(0, i)) == 0) {r = i + 1; break;}
    int x = r; v[x] = a[x] = 0;
    for (int i = x; i >= 1; i--) f[i] = query(i, n - 1);
    f[0] = g[n - 1] = n;
    l = x, r = x;
    while (l != 0 || r != n - 1) {
        int v1 = g[r], v2 = f[l];
        if (v1 == v2) break;
        if (v1 < v2) {
            while (g[r + 1] == g[r]) r++;
            v[r + 1] = a[r + 1] = g[r]; r++;
        }
        else {
            while (f[l - 1] == f[l]) l--;
            v[l - 1] = a[l - 1] = f[l]; l--;
        }
    }
    for (int i = 1; i <= x; i++)
        if (a[i] == -1) v[i] = v[i - 1];
    for (int i = n - 1; i >= x; i--)
        if (a[i] == -1) v[i] = v[i + 1];
    vector<int> t1, t2;
    for (int i = 0; i < n; i++)
        if (a[i] != -1) p[a[i]] = i;
        else t1.push_back(i);
    for (int i = 0; i < n; i++)
        if (p[i] == -1) t2.push_back(i);
    sort(t1.begin(), t1.end(), cmp);
    for (int i = 0; i < t1.size(); i++) a[t1[i]] = t2[i];
    vector<int> ans;
    for (int i = 0; i < n; i++) ans.push_back(a[i]);
    return ans;
}
