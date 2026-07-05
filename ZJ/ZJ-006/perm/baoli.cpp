#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int query(int l,int r);
void init(int c,int t){
    ;
}
vector<int> perm(int n){
    vector<int> vec,ze;
    for(int i=0;i<n;i++) vec.push_back(-1);
    int nwl,nwr;
    {
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(l,mid)) r=mid;
            else l=mid+1;
        }
        vec[l]=0;
        nwl=nwr=l;
    }
    for(int i=1;i<n;i++){
        if(query(nwl,nwr)>i){
            while(vec[ze.back()]>=0) ze.pop_back();
            vec[ze.back()]=i;
        }else if(query(0,nwr)>i){
            int l=0,r=nwl;
            while(l<r){
                int mid=(l+r)>>1;
                if(query(mid+1,nwr)>i) l=mid+1;
                else r=mid;
            }
            vec[l]=i;
            for(int j=l+1;j<nwl;j++) ze.push_back(j);
            nwl=l;
        }else{
            int l=nwr,r=n-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(query(nwl,mid)>i) r=mid;
                else l=mid+1;
            }
            vec[l]=i;
            for(int j=nwr+1;j<l;j++) ze.push_back(j);
            nwr=l;
        }
    }
    return vec;
}