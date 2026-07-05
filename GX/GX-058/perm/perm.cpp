#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cid;
void init(int c, int t) {
    cid=c;
    return;
}
map<pair<int,int>,int> pm;
int ask(int l,int r){
    if(l>r) return 0;
    //cout<<l<<" "<<r<<"\n";
    auto p=make_pair(l,r);
    if(pm.count(p)) return pm[p];
    return pm[p]=query(l,r);
}
vector<int> perm2(int n){
    vector<int> a(n,-1);
    int lst=n,res,lp;
    for(int i=0;i<n-1;i++){
        res=ask(i+1,n-1);
        if(res<lst) a[i]=res,lst=res,lp=i;
        if(res==0) break;
    }
    if(lst!=0) a[n-1]=0,lp=n-1;
    lst=n;
    for(int i=n-1;i>lp;i--){
        res=ask(0,i-1);
        if(res<lst) a[i]=res,lst=res;
        if(res==0) break;
    }
    return a;
}
std::vector<int> perm(int n) {
    pm.clear();
    if(cid==11||cid==12) return perm2(n);
    vector<int> a(n,-1),vec;
    set<int> st;
    for(int i=0;i<n;i++) st.insert(i);
    int lst=n,res;
    for(int i=0;i<n-1;i++){
        res=ask(i+1,n-1);
        if(res<lst){
            st.erase(i);
            a[i]=res,lst=res;
            vec.emplace_back(i);
        }
        if(res==0) break;
    }
    if(lst!=0){
        a[n-1]=0;
        st.erase(n-1),vec.emplace_back(n-1);
    }
    //for(auto x:vec) cout<<x<<" ";
    //cout<<"\n";
    int l=vec.back(),r=vec.back(),vr=1,tmp;
    vec.pop_back();
    for(;vr<n;){
        if(vec.empty()||a[vec.back()]!=vr){
            for(;r<n-1;r++){
                tmp=ask(l,r+1);
                if(tmp>vr) break;
            }
            r++,a[r]=vr,vr++,st.erase(r);
        }else l=vec.back(),vec.pop_back(),vr++;
        tmp=ask(l,r);
        for(;vr<tmp;){
            auto it=st.upper_bound(l);
            if(it==st.end()||*it>r) break;
            a[*it]=vr,vr++,st.erase(it);
        }
        vr=tmp;
    //for(auto x:a) cout<<x<<" ";
    //cout<<"  "<<vr<<"\n";
    }
    //for(auto x:st) a[x]=vr++;
    //for(auto x:a) cout<<x<<" ";
    //cout<<"\n";
    return a;
}