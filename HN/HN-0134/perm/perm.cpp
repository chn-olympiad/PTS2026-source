#include "perm.h"
#include<bits/stdc++.h>
/*
电力与工业优化联盟（APIO）

还有 T3 出题人是不是终末地玩多了

根本不会序数。

19 个样例诗人。

Day2两个ad-hoc，一个数据结构

传统题的没落，ad-hoc 时代的到来
*/
using namespace std;
int Type;
void init(int c, int t) {
    Type=c;
    return;
}
map<int,int> pre,suf;
vector<int> ans;
set<int> st;
int n;
int querypre(int x){
    if(pre.count(x)) return pre[x];
    return pre[x]=query(0,x);
}
int querysuf(int x){
    if(suf.count(x)) return suf[x];
    return suf[x]=query(x,n-1);
}
#define $(a,b) get<b>(a)
vector<tuple<int,int,int> > vec;
std::vector<int> perm(int _n) {
    n=_n;
    pre.clear();suf.clear();
    ans.clear();
    ans.shrink_to_fit();
    ans.assign(n,0);
    for(int i=0;i<n;++i) ans[i]=0;
    pre[n-1]=n;
    suf[0]=n;
    st.clear();
    vec.clear();
    int llast=n,rlast=n,p=n-1;
    for(int i=0;i<n-1;++i){
        int res=querysuf(i+1);
        if(res<llast){
            llast=res;
            vec.emplace_back(res,i,-1);
            if(res==0){
                p=i;
                break;
            }
        }
    }
    if(p==n-1){
        vec.emplace_back(0,n-1,-1);
    }
    for(int i=n-1;i>p;--i){
        int res=querypre(i-1);
        if(res<rlast){
            rlast=res;
            vec.emplace_back(res,i,-1);
        }
    }
    sort(vec.begin(),vec.end());
    int l=$(vec[0],1),r=$(vec[0],1);
    st.clear();
    for(int i=0;i<vec.size();++i){
        tuple<int,int,int> id=vec[i];
        int pos=$(id,1);
        ans[pos]=$(id,0);
        while(l>pos){
            --l;
            if(ans[l]==0) st.insert(l);
        }
        while(r<pos){
            ++r;
            if(ans[r]==0) st.insert(r);
        }
        int val=(i==vec.size()-1?n:$(vec[i+1],0));
        for(int j=$(id,0)+1;j<val;++j){
            ans[(*st.begin())]=j;
            st.erase(st.begin());
        }
    }
    return ans;
}