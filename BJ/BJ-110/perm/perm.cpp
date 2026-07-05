#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int ans[300010],ls[300010],rs[300010]; bool A;
void init(int c, int t) {
    if (c==9||c==10) A=1;
    return;
}
int binary(int n){
    int l=0,r=n-1;
    while (l<r){
        int mid=(l+r>>1);
        if (query(l,mid)==0) l=mid+1;
        else r=mid;
    }
    return l;
}
set <int> st,idx; vector <pair<int,int>> vc;
void solve(int L,int R,int l,int r,int val,int flag){
    if (l==L&&r==R) return ;
    if (l==L||flag==1){
        int tmp=query(l,r+1);
        if (tmp!=val){
            ans[r+1]=val,st.erase(val);
            vc.push_back({r+1,tmp});
        }solve(L,R,l,r+1,tmp,(tmp!=val?0:1)); return ;
    }
    if (r==R||flag==2){
        int tmp=query(l-1,r);
        if (tmp!=val){
            ans[l-1]=val,st.erase(val);
            vc.push_back({l-1,tmp});
        }solve(L,R,l-1,r,tmp,(tmp!=val?0:2)); return ;
    }
    int tmp=query(l,R);
    if (tmp!=val){
        int tmp=query(l,r+1);
        if (tmp!=val){
            ans[r+1]=val,st.erase(val);
            vc.push_back({r+1,tmp});
        }
        solve(L,R,l,r+1,tmp,(tmp!=val?0:1)); return ;
    }
    else{
        int tmp=query(l-1,r);
        if (tmp!=val){
            ans[l-1]=val,st.erase(val);
            vc.push_back({l-1,tmp});
        }
        solve(L,R,l-1,r,tmp,(tmp!=val?0:2)); return ;
    }
}
vector<int> perm(int n) {
    st.clear(); vc.clear();
    memset(ans,-1,sizeof(ans));
    for (int i=0; i<n; i++) st.insert(i);
    int id=(A?0:binary(n));
    solve(0,n-1,id,id,1,0);
    ans[id]=0; st.erase(0);
    int l=id,r=id;
    for (auto x:vc){
        if (x.first<l){
            for (int i=l-1; i>=x.first; i--){
                if (ans[i]==-1) ans[i]=(*st.begin()),st.erase(ans[i]);
            } l=x.first;
        }
        else{
            for (int i=r+1; i<=x.first; i++){
                if (ans[i]==-1) ans[i]=(*st.begin()),st.erase(ans[i]);
            } r=x.first;
        }
    }
    vector <int> vc;
    for (int i=0; i<n; i++) vc.push_back(ans[i]);
    return vc;
}

