#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
using LL = long long;
using PII = pair<int, int>;
const int N = 30010;

int C;
bool st[N];

vector<int> perm(int n){
    vector<int> a(n);
    if(C == 9 || C == 10){
        for(int i = 0; i < n; i++) st[i] = 0;
        int idx = 1, last = 0;
        a[1] = 0;
        for(int i = 1; i < n; i++){
            int x = query(0, i);
            if(x != last){
                a[i] = last;
                st[last] = true;
                last = x;
            }
        }
        for(int i = 1; i < n; i++){
            if(a[i]) continue;
            while(st[idx]) idx++;
            st[idx] = 1;
            a[i] = idx;
        }
        return a;
    }
    int pos = 0;
    int l = 0, r = n - 1;
    while(l < r){
        int mid = l + r >> 1;
        if(query(l, mid)) r = mid;
        else l = mid + 1;
    }
    pos = r;
    int now = 2;
    l = pos, r = pos;
    if(n - r > l){
        while(r != n - 1){
            if(!l){
                a[++r] = now - 1;
                now++;
                continue;
            }
            int x = query(l, r + 1);
            if(x == now) a[++r] = now - 1;
            else if(x == now - 1 && l) a[--l] = now-1;
            now++;
        }
    }
    else{
        while(l){
            if(r == n - 1){
                a[--l] = now - 1;
                now++;
                continue;
            }
            int x = query(l - 1, r);
            if(x == now) a[--l] = now - 1;
            else if(x == now - 1 && r != n - 1) a[++r] = now-1;
            now++;
        }
    }
    while(l) a[--l] = now++ - 1;
    while(r != n - 1) a[++r] = now++ - 1;
    return a;
}

void init(int c, int t){
    C = c;
    return;
}
