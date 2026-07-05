#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int Max = 3e4 + 9;
bool v[Max];
int cc,tt,g[Max];
void init(int c,int t) {
    cc = c,tt = t;
    return ;
}
vector<int> perm(int n){
    memset(v,0,sizeof(v));
    memset(g,-1,sizeof(g));
    int l = -1;
    for(int i = 0;i < n-1;i++) {
        int t = query(i+1,n-1);
        if(t != l) l = t,g[i] = t,v[t] = 1;
        if(l == 0) break;
    }
    l = -1;
    for(int i = n-1;i > 0;i--) {
        int t = query(0,i-1);
        if(t != l) l = t,g[i] = t,v[t] = 1;
        if(l == 0) break;
    }
    l = 0;
    for(int i = 0;i < n;i++) {
        if(g[i] == -1) {
            while(v[l]) l++;
            g[i] = l,v[l] = 1;
        }
    }
    vector<int> q;
    for(int i = 0;i < n;i++) q.push_back(g[i]);
    return q;
}