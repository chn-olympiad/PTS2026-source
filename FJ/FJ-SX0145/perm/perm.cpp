#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 5;
int c, T, wl[N], wr[N]; 
void init(int c, int t) { ::c = c, T = t; }
int query(int l, int r) ;
vector <int> perm(int n) {
    vector <int> p; p.resize(n); int res = -1; 
    for (int i = 0; i < n; i++) wl[i] = wr[i] = 0; 
    for (int i = 1; i < n; i++) {
        wl[i] = query(i, n - 1);
        if (!wl[i]) {res = i - 1; break; } 
    }
    if (res == -1) res = n - 1; 
    for (int i = res; i < n - 1; i++) wr[i] = query(0, i); 
    wr[n - 1] = wl[0] = n; 
    p[res] = 0; int nl = res, nr = res; set <int> o;
    for (int i = 1; i < n; i++) {
        if (wr[nr] > i && wl[nl] > i) 
            p[*o.begin()] = i, o.erase(o.begin());
        else if (wr[nr] > i) {
            nl--;
            while (wl[nl] <= i) o.insert(nl--);
            p[nl] = i; 
        } else {
            nr++;
            while (wr[nr] <= i) o.insert(nr++);
            p[nr] = i;
        }
    }
    // for (auto i : p) cerr << i << ' '; cout << '\n';
    return p; 
}