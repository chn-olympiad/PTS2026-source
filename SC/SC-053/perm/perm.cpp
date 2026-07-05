#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int T){
    return;
}
vector<int> perm(int n){
    map<pair<int,int>,int>mp;
    vector<int>ans(n);
    auto get=[&](int l,int r)->int{
        if(mp.find({l,r})!=mp.end())return mp[{l,r}];
        if(l==0&&r==n-1)return n;
        return mp[{l,r}]=query(l,r);
    };
    int l=0,r=n-1,pos0=0;
    while(l<=r){
        int mid=(l+r>>1);
        if(get(0,mid)!=0)r=mid-1,pos0=mid;
        else l=mid+1;
    }
    l=r=pos0;
    set<int>st;
    for(int i=1;i<n;i++){
        if(get(l,r)>i){
            auto it=st.begin();
            int p=*it;st.erase(it);
            ans[p]=i;
            continue;
        }
        auto L=[&]()->void{
            while(1){
                if(l>=2){
                    l-=2;
                    int x=get(l,r);
                    if(x>i){
                        l++;
                        if(get(l,r)>i)ans[l]=i;
                        else ans[--l]=i,st.insert(l+1);
                        break;
                    }
                    st.insert(l+1),st.insert(l);
                }else{
                    l--;
                    int x=get(l,r);
                    if(x>i){
                        ans[l]=i;
                        break;
                    }
                    st.insert(l);
                }
            }
        };
        auto R=[&]()->void{
            while(1){
                if(r<n-2){
                    r+=2;
                    int x=get(l,r);
                    if(x>i){
                        r--;
                        if(get(l,r)>i)ans[r]=i;
                        else ans[++r]=i,st.insert(r-1);
                        break;
                    }
                    st.insert(r-1),st.insert(r);
                }else{
                    r++;
                    int x=get(l,r);
                    if(x>i){
                        ans[r]=i;
                        break;
                    }
                    st.insert(r);
                }
            }
        };
        if(mp.find({0,r})!=mp.end()){
            int mex=get(0,r);
            if(mex>i)L();
            else R();
        }else{
            int mex=get(l,n-1);
            if(mex>i)R();
            else L();
        }
    }
    return ans;
}