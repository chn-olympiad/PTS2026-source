#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
    return;
}
namespace _____{
    using namespace std;
    const int N=1e5+10;
    int p[N],l[N],r[N];
    void solve(int L,int R,int Mex){
        if(L==R){
            p[L]=0;return ;
        }
        int vl=p[L],vr=p[R];
        if(vl==-1) vl=query(L+1,R);
        if(vr==-1) vr=query(L,R-1);
        if(vl!=Mex) p[L]=vl;
        if(vr!=Mex) p[R]=vr;
        if(vl==Mex&&vr==Mex){
            solve(L+1,R-1,Mex);
        }else{
            if(vl>vr){
                for(int i=vl+1;i<Mex;i++){
                    l[i]=L,r[i]=R;
                }solve(L+1,R,vl);
            }else{
                for(int i=vr+1;i<Mex;i++){
                    l[i]=L,r[i]=R;
                }solve(L,R-1,vr);
            }
        }
    }
    vector<int> perm(int n){
        for(int i=0;i<n;i++) p[i]=-1,l[i]=-1,r[i]=-1;
        solve(0,n-1,n);
        set<int> st;
        for(int i=0;i<n;i++) if(p[i]==-1) st.insert(i);
        for(int i=0;i<n;i++){
            if(l[i]==-1&&r[i]==-1){
                continue;
            }else{
                auto it=st.lower_bound(l[i]);
                p[*it]=i;st.erase(it);
            }
        }
        vector<int> Pr(n);
        for(int i=0;i<n;i++) Pr[i]=p[i];return Pr;
    }
}
std::vector<int> perm(int n) {
    return _____::perm(n);
}