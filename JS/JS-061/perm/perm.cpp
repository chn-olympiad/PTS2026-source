#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e4+10;
int ary[MAXN];
void init(int c, int t) {
    return;
}
int srch(int n,int frm,bool torght,int aim){
    if(torght){
        int l=frm,r=n-1;
        while(l<r){
            int mid=(l+r)/2;
            if(query(0,mid)==aim) l=mid+1;
            else r=mid;
        }
        return l;
    }
    else{
        int l=0,r=frm;

        while(l<r){
            int mid=(l+r+1)/2;
            if(query(mid,n-1)==aim) r=mid-1;
            else l=mid;
        }
        return l;
    }

}
vector<int> perm(int n) {

    memset(ary,-1,sizeof(ary));
    int l,r,fir;
    fir=l=r=srch(n,0,true,0);
    ary[l]=0;
    while(l>0){
        int aim=query(l,n-1);
        l=srch(n,l-1,false,aim);
        ary[l]=aim;
    }
    while(r<n-1){
        int aim=query(0,r);
        r=srch(n,r+1,true,aim);
        ary[r]=aim;
    }
    set<int> lt;
    for(int i=0;i<n;i++)
        lt.insert(i);
    for(int i=0;i<n;i++)
        if(ary[i]!=-1) lt.erase(ary[i]);
    for(int i=0;i<fir;i++){
        if(ary[i]==-1) {
            ary[i]=*(lt.upper_bound(ary[i-1]));
            lt.erase(ary[i]);
        }
    }
    for(int i=n-1;i>fir;i--){
        if(ary[i]==-1) {
            ary[i]=*(lt.upper_bound(ary[i+1]));
            lt.erase(ary[i]);
        }
    }

    vector<int> ans;
    for(int i=0;i<n;i++)
        ans.push_back(ary[i]);
    return ans;
}
