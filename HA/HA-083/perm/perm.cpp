#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
const int N = 3e4+5; 
int ls[N], rs[N]; 

void init(int c, int t) {
    return;
}
//g++ grader.cpp perm.cpp -o i -std=gnu++14 -O2 -static

vector <int> perm (int n) {
    memset(ls, 0, sizeof ls); 
    memset(rs, 0, sizeof rs); 
    ls[n-1] = n; 
    int p = 0; 
    for (int i = n-2;i >= 0;i--) {
        ls[i] = query(0, i); 
        if (ls[i] == 0) {
            p = i+1; break; 
        }
    }
    rs[0] = n; 
    for (int i = 1;i <= p;i++) rs[i] = query(i, n-1); 
    vector <int> a(n); 
    a[p] = 0; 
    int l, r; l = r = p;
    vector <int> td;  
    int k = 1; 
    while (l > 0 || r < n-1) {
        if (ls[r] < rs[l]) {
            int t = ls[r];
            r++;  
            while (ls[r] <= t) {
                td.push_back(r); 
                r++; 
            }
            a[r] = t; 
            int nt = min(ls[r], rs[l]); 
            k = t+1; 
            while (k < nt) {
                int x = td.back(); td.pop_back(); 
                a[x] = k; 
                k++; 
            }
        }
        else {
            int t = rs[l]; 
            l--; 
            while (rs[l] <= t) {
                td.push_back(l); 
                l--; 
            }
            a[l] = t; 
            int nt = min(ls[r], rs[l]); 
            k = t+1; 
            while (k < nt) {
                int x = td.back(); td.pop_back(); 
                a[x] = k; 
                k++; 
            }
        }
    }
    return a; 
}
