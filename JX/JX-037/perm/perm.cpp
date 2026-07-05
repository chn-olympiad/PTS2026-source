#include "perm.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#define pii pair<int, int>
using namespace std;
const int N = 3e4 + 5;
void init(int c, int t){
    return;
}
map<pii, int> ma;
int qry(int l, int r){
    pii p = {l, r};
    if(!ma[p]) ma[p] = query(l, r);
//    cerr << "qry:" << l << ' ' << r << ' ' << ma[p] << '\n';
    return ma[p];
}
pii st[N];
int indr, indl;
vector<int> ans;
set<int> vis;
int qmx(){
    auto it = vis.end();
    it--;
//    cerr << "qmx:" << (*it) << '\n';
    return *it;
}
void del(int x){
//    cerr << "del:" << x << '\n';
    vis.erase(x);
}
vector<int> perm(int n){
    double f1 = clock();
    ma.clear();
    indr = 0, indl = 1;
    ans.clear();
    ans.resize(n);
    int ind0 = 0;
    for(int i = 0;i < n;i++){
        vis.insert(i);
    }
    int la = n;
    for(int i = n - 1;i >= 1;i--){
        int q = qry(0, i - 1);
        if(q != la){
            st[++indr] = {i, q};
            ans[i] = q;
            del(q);
        }
        if(q == 0){
            ind0 = i;
            break;
        }
        la = q;
    }
    la = n;
    for(int i = 0;i < ind0;i++){
        int q = qry(i + 1, st[indl].first);
        if(la == q){
            ans[i] = qmx();
            del(ans[i]);
        }else{
            ans[i] = q;
            del(ans[i]);
            while(indl < indr && st[indl].second > ans[i]){
                for(int j = st[indl + 1].first + 1;j <= st[indl].first - 1;j++){
                    ans[j] = qmx();
                    del(ans[j]);
                }
                indl++;
            }
        }
        la = q;
    }
    while(indl < indr){
        for(int j = st[indl + 1].first + 1;j <= st[indl].first - 1;j++){
            ans[j] = qmx();
            del(ans[j]);
        }
        indl++;
    }
    double f2 = clock();
//    cerr << (f2 - f1) / CLOCKS_PER_SEC << '\n';
    return ans;
}
