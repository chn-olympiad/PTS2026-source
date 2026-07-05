#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=l;i<=r;++i)
void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
    vector<int> ans(n,-1);
    vector<int> st;
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1,t=query(l,mid);
        if(t!=0) r=mid;
        else l=mid+1;
    } 
    int pos=l,ti=0,ls=1;
    ans[pos]=0;
    while(ti<n-1){
        ++ti;
        // cout<<ti<<"\n";
        if(ls>ti){
            int t=st.back();st.pop_back();
            ans[t]=ti;
            continue;
        }
        int ql=query(0,r);
        if(ql>ti){
            int kl=0,kr=l-1;
            while(kl<kr){
                int mid=(kl+kr+1)>>1,t=query(mid,r);
                // cout<<kl<<" "<<kr<<" "<<mid<<"\n";
                if(t<=ti) kr=mid-1;
                else kl=mid; 
            }
            rep(i,kl+1,l-1) st.push_back(i);
            l=kl,ls=query(l,r),ans[l]=ti;
        }
        else{
            int kl=r+1,kr=n-1;
            while(kl<kr){
                int mid=(kl+kr)>>1,t=query(l,mid);
                if(t<=ti) kl=mid+1;
                else kr=mid; 
            }
            rep(i,r+1,kr-1) st.push_back(i);
            r=kr,ls=query(l,r),ans[r]=ti;
        }
    }
    return ans;
}
