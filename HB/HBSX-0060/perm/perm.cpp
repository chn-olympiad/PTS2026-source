#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int ans[30005], a[30005], b[30005], aa[30005], bb[30005], C, T;
bool hav[15], fl[30005]; map<int, int> mp;
void init(int c, int t) { C = c; T = t; return ; }
int qry(int ll, int rr) { ll++; rr++; return min(bb[ll-1], aa[rr+1]); }
vector<int> perm(int n) {
    mp.clear();
    for(int i = 1;i <= n;i++) a[i] = b[i] = 0;
    a[1] = n; int pp = n+1; b[n] = n;
    for(int i = 2;i <= n;i++) {
        a[i] = query(i-1, n-1);
        if(a[i] == 0) { pp = i; break; }
    } for(int i = pp-1;i < n;i++) 
        b[i] = query(0, i-1);
    b[n] = n; aa[1] = bb[n] = 0;
    for(int i = 0;i <= n + 1;i++) aa[i] = bb[i] = 0;
    for(int i = 2;i <= n;i++) aa[i] = b[i-1];
    for(int i = 1;i < n;i++) bb[i] = a[i+1]; aa[n + 1] = n, bb[0] = n;
    for(int i = n-1;i >= 1;i--) aa[i] = min(aa[i], aa[i+1]);
    for(int i = 2;i <= n;i++) bb[i] = min(bb[i], bb[i-1]);
    int L = 1, R = n, pos = 0;
    while(L <= R) {
        int mid = (L + R) >> 1;
        if(qry(0, mid-1) > 0) pos = mid, R = mid - 1;
        else L = mid + 1;
    } for(int i = 1;i <= n;i++) ans[i] = 0; 
    L = pos, R = pos; int now = 1; 
    while(now < n) { int p = 0;
        if(L > 1 && qry(0, R-1) > now) {
            int l = 1, r = L-1;
            while(l <= r) {
                int mid = (l + r) >> 1;
                if(qry(mid-1, R-1) > now) p = mid, l = mid + 1;
                else r = mid - 1;
            } int y = qry(p-1, R-1); ans[p] = now;
            for(int i = p+1;i < L;i++) mp[i] = 1;
            if(y == now+1) now++;
            else {
                int _pos = p + 1;
                int add = now + 1; queue<int> qqq;
                for(auto x : mp) {
                    ans[x.first] = add; add++; 
                    qqq.push(x.first); if(add == y) break;
                } while(!qqq.empty()) mp.erase(qqq.front()), qqq.pop();
                now = y;
            } L = p;
        } else {
            int l = R+1, r = n; 
            while(l <= r) {
                int mid = (l + r) >> 1;
                if(qry(L-1, mid-1) > now) p = mid, r = mid - 1;
                else l = mid + 1;
            } int y = qry(L-1, p-1); ans[p] = now;
            for(int i = R+1;i < p;i++) mp[i] = 1;
            if(y == now+1) now++;
            else {
                int _pos = L;
                int add = now+1; queue<int> qqq;
                for(auto x : mp) {
                    ans[x.first] = add; add++; 
                    qqq.push(x.first); if(add == y) break;
                } while(!qqq.empty()) mp.erase(qqq.front()), qqq.pop();
                now = y;
            } R = p; 
        }  
    } vector<int> ret;
    for(int i = 1;i <= n;i++) ret.push_back(ans[i]);
    return ret;
}