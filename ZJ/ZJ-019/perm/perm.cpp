#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
std::map<pair<int,int>,int> mp;
int my_query(int l,int r){
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
std::vector<int> perm(int n) {
    mp.clear();
    std::vector<int> ans(n),num(n);
    for(int i=0; i < n; i++)ans[i]=-1,num[i]=-1;
    int pos=n-1;
    num[0]=n;
    for(int i=1; i < n; i++){
        num[i]=my_query(i,n-1);
        if(!num[i]){
            pos=i-1;break;
        }
    }
    if(pos!=n-1)num[n-1]=n;
    for(int i=n-2; i > pos; i--)
        num[i]=my_query(0,i);
    ans[pos]=0;
    int lb=pos,rb=pos;
    int tg=1;
    std::set<int> st;
    int l,r;
    int tgl=my_query(0,pos);
    while(tg<n){
        if(num[lb]<=tg){
            l=0,r=lb-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(num[mid+1]>tg)l=mid+1;
                else r=mid;
            }
            for(int i=l+1; i < lb; i++)st.insert(i);
            lb=l;
            ans[lb]=tg;
        }
        else{
            l=rb+1,r=n-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(num[mid]>tg)r=mid;
                else l=mid+1;
            }
            for(int i=rb+1; i < l; i++)st.insert(i);
            rb=l;
            ans[rb]=tg;
        }
        int tmp;//=my_query(lb,rb);
        if(rb==pos)tmp=min(num[lb],tgl);
        else tmp=min(num[lb],num[rb]);
        for(int i=tg+1; i < tmp; i++){
            ans[*st.begin()]=i;st.erase(st.begin());
        }
        tg=tmp;
    }
    return ans;
}
