#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){
    return;
}
// int find_zero(int n){
//     int l=0,r=n-1;
//     while(l<r){
//         int mid=(l+r)>>1;
//         if(query(1,mid)>0)
//             r=mid;
//         else
//             l=mid+1;
//     }
//     return l;
// }
std::vector<int> perm(int n) {
    // cerr<<"perm!"<<endl;
    vector<int> a(n,-1),spc;
    map<pair<int,int>,int> q;

    auto Q=[&](int l,int r){
        if(l==0 && r==n-1) return n;    // Note: check.
        if(q.find({l,r})!=q.end()){
            return q[{l,r}];
        }
        return q[{l,r}]=query(l,r);
    };

    int zer=n-1;    // ru1 dong4 ba3 0 zhao3 chu1 lai2.
    while(zer>0 && Q(0,zer-1))
        --zer;

    a[zer]=0;

    int lv=Q(0,zer),rv=Q(zer,n-1);
    for(int l=zer,r=zer,now=1,tmp=0;now<n;){
        // printf("(%d,%d) (%d,%d)\n",l,lv,r,rv);fflush(stdout);
        // fan guo lai pan ding ke yi sheng yi ci zuo dao n+logn
        if(lv<rv){
            do{
                // assert(r<n-1);
                tmp=Q(0,r+1);
                spc.push_back(++r);
                while(now<min(rv,tmp)){
                    a[spc.back()]=now++;
                    spc.pop_back();
                }
            }while(r<n-1 && tmp<=rv);
            lv=tmp;
        }else{
            do{
                // assert(l-1>=0);
                tmp=Q(l-1,n-1);
                spc.push_back(--l);
                while(now<min(lv,tmp)){ 
                    a[spc.back()]=now++;
                    spc.pop_back();
                }
            }while(l>0 && tmp<=lv);
            rv=tmp;
        }
    }
    return a;
}
