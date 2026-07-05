#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)

int cs;
void init(int c, int t) {
    cs = c;
    return;
}

map<int, int> L, R;
int getL(int x) {
    if(L.find(x) != L.end()) return L[x];
    else {
        L[x] = query(0, x);
        return L[x];
    }
}
int getR(int x, int n) {
    if(R.find(x) != R.end()) return R[x];
    else {
        R[x] = query(x, n - 1);
        return R[x];
    }
}

int find0(int n) {
    L[n - 1] = R[0] = n;
    per(i, n - 2, 0) 
        if(getL(i) == 0) return i + 1;
    return 0;
}

std::vector<int> perm(int n) {
    vector<int> A(n);
    vector<bool> vis(n);
    rep(i, 0, n - 1) A[i] = -1, vis[i] = 0;

    // find 0
    int p0 = find0(n);
    A[p0] = 0; vis[0] = 1;

    bool f = 1;
    rep(i, p0 + 1, n - 1) {
        if(getL(i) != getL(i - 1)) {
            A[i] = getL(i - 1);
            vis[A[i]] = 1;
        }
    }
    
    getR(p0, n);
    per(i, p0 - 1, 0) {
        if(getR(i, n) != getR(i + 1, n)) {
            A[i] = getR(i + 1, n);
            vis[A[i]] = 1;
        }
    }

    vector<int> B;
    rep(i, 0, n - 1) {
        if(A[i] != -1) B.push_back(A[i]);
    }

    int lb = 0, rb = 0, nb = B.size();
    rep(i, 0, nb - 1) {
        if(B[i] == 0) {lb = rb = i; break;}
    }

    int pos = 0;
    int l = p0, r = p0;
    while(lb >= 0 || rb < nb) {
        if(lb >= 0 && (rb >= nb || lb == 0 || (rb < nb - 1 && B[lb - 1] < B[rb + 1]))) { //left 
            l--; lb--;
            while(l >= 0 && A[l] == -1) {
                while(vis[pos] == 1) pos++;
                A[l--] = pos; vis[pos] = 1;
            }
        } else {
            r++; rb++;
            while(r < n && A[r] == -1) {
                while(vis[pos] == 1) pos++;
                A[r++] = pos; vis[pos] = 1;
            }
        }
    }

    //rep(i, 0, n - 1) printf("%d ", A[i]);
    //puts("");

    L.clear(), R.clear();
    return A;
}
