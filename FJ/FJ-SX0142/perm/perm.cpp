#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int n, p[31415], ln, rn, now;

int qry[31415]; set<int> hyw;
unordered_map<unsigned long long, int> jy;
int myquery(int l, int r){
    unsigned long long hsh = (unsigned)l;
    hsh = (hsh << 32) | ((unsigned)r);
    if(jy.count(hsh)) return jy[hsh];
    return jy[hsh] = query(l, r);
}
void findzero(){
    int l = 0, r = n - 1;
    while(l < r){
        int mid = (l + r) >> 1;
        if(myquery(l, mid)) r = mid;
        else l = mid + 1;
    }
    ln = rn = l; now = 1; p[l] = 0; hyw.erase(l);
}
void solve(){
    while(now < n){
        int l, r, nw;
        if(ln && myquery(0, rn) > now){
            l = 0, r = ln - 1;
            while(l < r){
                int mid = (l + r + 1) >> 1;
                if(myquery(mid, rn) > now) l = mid;
                else r = mid - 1;
            }
            p[ln = l] = now; hyw.erase(l);
        }else{
            l = rn + 1, r = n - 1;
            while(l < r){
                int mid = (l + r) >> 1;
                if(myquery(ln, mid) > now) r = mid;
                else l = mid + 1;
            }
            p[rn = r] = now; hyw.erase(l);
        }
        nw = myquery(ln, rn);
        auto it = hyw.upper_bound(ln);
        for(int i = now + 1; i < nw; i++)
            p[*it] = i, hyw.erase(it++);
        now = nw;
    }
}

void init(int c, int t){}

std::vector<int> perm(int _n){
    memset(p, -1, sizeof p); memset(qry, -1, sizeof qry);
    n = _n; jy.clear(); hyw.clear(); for(int i = 0; i < n; i++) hyw.insert(i);
    findzero(); solve(); vector<int> res;
    for(int i = 0; i < n; i++) res.push_back(p[i]);
    return res;
}
