#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){
    return;
}
vector<int> perm(int n){
    vector<int> a(n,-1);
    if(n==1){
        a[0]=0;
        return a;
    }
    set<int> st;
    for(int i=0;i<n;++i)st.insert(i);
    a[0]=query(1,n-1);a[n-1]=query(0,n-2);
    int l=0,r=n-1;
    int x=a[0],y=a[n-1];
    int xid=0,yid=n-1;
    while(x!=0&&y!=0){
        if(x>y){
            int vl=query(l+2,yid);
            if(vl<x){
                a[l+1]=vl;
                x=vl;xid=l+1;
            }
            ++l;
        }
        else{
            int vl=query(xid,r-2);
            if(vl<y){
                a[r-1]=vl;
                y=vl;yid=r-1;
            }
            --r;
        }
    }
    if(!x){
        while(r>l+1){
            int vl=query(0,r-2);
            if(vl<y){
                a[r-1]=vl;
                y=vl;
            }
            --r;
        }
    }
    else{
        while(l<r-1){
            int vl=query(l+2,n-1);
            if(vl<x){
                a[l+1]=vl;
                x=vl;
            }
            ++l;
        }
    }
    vector<pair<int,int>> zy;
    for(int i=0;i<n;++i){
        if(a[i]==-1)continue;
        st.erase(a[i]);
        if(a[i]==0){
            l=r=i;
            continue;
        }
        zy.emplace_back(a[i],i);
    }
    sort(zy.begin(),zy.end());
    for(auto [val,id]:zy){
        while(id>r){
            ++r;
            if(a[r]==-1){
                a[r]=*st.begin();st.erase(st.begin());
            }
        }
        while(id<l){
            --l;
            if(a[l]==-1){
                a[l]=*st.begin();st.erase(st.begin());
            }
        }
    }
    return a;
}
