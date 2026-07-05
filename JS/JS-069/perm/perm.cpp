#include<bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans,mp;
    std::set<int> st;
    for(int i=1;i<=n;i++){
        ans.push_back(-1);
        mp.push_back(0);
        st.insert(i-1);
    }
    ans[n-1]=query(0,n-2);
    ans[0]=query(1,n-1);
    st.erase(ans[0]);
    st.erase(ans[n-1]);
    int l=1,r=n-2;
    int minl=ans[0],minr=ans[n-1];
    while(l<=r){
        if(minl<minr){
            int t=query(0,r-1);
            if(t==minr){
                mp[r]=minr;
                r--;
                continue;
            }
            ans[r]=t;
            st.erase(t);
            r--;
            minr=std::min(minr,t);
        }else{
            int t=query(l+1,n-1);
            if(t==minl){
                mp[l]=minl;
        // std::cout<<l<<' '<<r<<' '<<minl<<' '<<minr<<'\n';
                l++;
                continue;
            }
            ans[l]=t;
            st.erase(t);
            l++;
            minl=std::min(minl,t);
        }
    }
    for(int i=0;i<n;i++){
        if(ans[i]==-1){
            ans[i]=*st.lower_bound(mp[i]);
            st.erase(ans[i]);
        }
    }
    return ans;
}
