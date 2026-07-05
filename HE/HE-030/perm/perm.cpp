#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <map>
#include "perm.h"
using namespace std;
int tp;
void init(int c, int t){
    tp = c; 
    return;
}
struct node{
    int l, r, ans;
};
int Mex(vector<int>p, int n, int l, int r){
    vector<int> vis(n + 1, 0);
    for(int i = l; i <= r; ++i) vis[p[i]]++;
    for(int i = 0; i < n + 1; ++i) if(!vis[i]) return i;
}
vector<int> perm(int n){
    if(tp >= 1 && tp <= 3){
        vector<int> a(n);
        for(int i = 0; i < n; ++i) a[i] = i + 1;
        vector<node> pm;
        for(int i = 0; i < n; ++i){
            for(int j = i; j < n; ++j){
                int k = query(i, j);
                pm.push_back({i, j, k});
            }
        }
        do{
            vector<int> tmp(n);
            int f = 0;
            for(int i = 0; i < n; ++i) tmp[i] = a[i] - 1;
            for(int qaq = 0; qaq < pm.size(); ++qaq){
                int k = Mex(tmp, n, pm[qaq].l, pm[qaq].r);
                if(k != pm[qaq].ans){f = 1; break;}
            }
            if(!f) return tmp;
        }while(next_permutation(a.begin(), a.end()));
    }
    else if(tp >= 9 && tp <= 10){
        vector<int> a(n);
        a[0] = 0;
        map<pair<int,int>, int> qr;
        int mx = 1;
        qr[{0, 0}] = 1;
        vector<int> vis(n + 1); 
        int now = 1;
        for(int i = 1; i < n; ++i){
            qr[{0, i}] = query(0, i);
            if(qr[{0, i}] > qr[{0, i - 1}]){
                a[i] = qr[{0, i - 1}];
                vis[a[i]] = 1;
            } 
        }
        return a;
    }
    else if(tp >= 11 && tp <= 12){
        vector<int> a(n);
        vector<int> vis(n, 0);
        int l = 0, r = n - 1, mid = 0, z = 0;
        while(l <= r){
            mid = (l + r) >> 1;
            int k = query(0, mid);
            if(k >= 1) z = mid, r = mid - 1;
            else l = mid + 1;
        }
        a[z] = 0;
        int cnt = 1;
        l = r = z;
        while(cnt <= n - 1){ 
            if(l > 0){
                int k = query(l - 1, r);
                if(k == cnt + 1) a[l - 1] = cnt++, --l;
                else a[r + 1] = cnt++, ++r;
            }
            else {
                int k = query(l, r + 1);
                if(k == cnt + 1) a[r + 1] = cnt++, ++r;
                else a[l - 1] = cnt++, --l;
            }
        }
        return a;
    }
    else{
        vector<int> a(n);
        vector<int> vis(n, 0);
        int l = 0, r = n - 1, mid = 0, z = 0;
        while(l <= r){
            int mid = (l + r) >> 1;
            int k = query(0, mid);
            if(k >= 1) z = mid, r = mid - 1;
            else l = mid + 1;
        }
        a[z] = 0; 
        a[n - 1] = query(1, n - 2);
        a[0] = query(2, n - 1);
        vis[a[z]] = vis[a[n - 1]] = vis[a[0]] = 1;
        l = r = z;
        map<pair<int,int>, int> qr;
        for(int i = 1; i < n; ++i){
            if(vis[i]) continue;
            if(!qr[{l, r}]) qr[{l, r}] = query(l, r);
            qr[{l, n - 1}] = query(l, n - 1);
            if(qr[{l, n - 1}] >= i + 1){
                int L = r + 1, R = n - 1, mid = 0, rk = 0;
                while(L <= R){
                    mid = (L + R) >> 1;
                    qr[{l, mid}] = query(l, mid);
                    if(qr[{l, mid}] >= i + 1) r = mid - 1, rk = mid;
                    else l = mid + 1; 
                }
                a[rk] = i;
                for(int j = i; j < qr[{l, rk}]; ++j) vis[j] = 1;
                r = rk;
            }
            else{
                int L = 0, R = l - 1, mid = 0, rk = 0;
                while(L <= R){
                    mid = (L + R) >> 1;
                    qr[{mid, r}] = query(mid, r);
                    if(qr[{mid, r}] >= i + 1) l = mid + 1, rk = mid;
                    else r = mid - 1;
                }
                a[rk] = i;
                for(int j = i; j < qr[{rk, r}]; ++j) vis[j] = 1;
                l = rk; 
            }
            return a;
        }
    }
}
