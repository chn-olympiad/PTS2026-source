#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
int l[40005],r[40005],ml=0,mr=0;
vector<int> pos,ans;
std::vector<int> perm(int n) {
    ans.clear();
    pos.resize(40005);
    for(int i=0;i<=n;i++){
        l[i]=0,r[i]=n-1;
        pos[i]=-1;
        ml=n;
        mr=-1;
    }
    int now=0,last=n-1;
    while(now<n){
        int ll=l[now],rr=r[now],tmp;
        while(ll<rr){
            if(ll>=ml&&rr<=mr) break;
            int mid=(ll+rr)>>1;
            if(mr<=rr&&mr!=-1){
                // cout<<"< "<<ml<<" "<<mid<<'\n';
                tmp=query(ml,mid);
                for(int i=now;i<tmp;i++) l[i]=max(l[i],ml),r[i]=min(r[i],mid);
                if(tmp>now) rr=mid;
                else ll=mid+1;
                continue;
            }
            if(ml>=ll&&ml!=n){
                mid=(ll+rr+1)>>1;
                // cout<<"> "<<mid<<" "<<mr<<'\n';
                tmp=query(mid,mr);
                for(int i=now;i<tmp;i++) l[i]=max(l[i],mid),r[i]=min(r[i],mr);
                if(tmp>now) ll=mid;
                else rr=mid-1;
                continue;
            }
            tmp=query(ll,mid);
            for(int i=now;i<tmp;i++) l[i]=max(l[i],ll),r[i]=min(r[i],mid);
            if(tmp>now) rr=mid;
            else ll=mid+1;
        }
        // cout<<"now="<<now<<" "<<ll<<" "<<ml<<" "<<mr<<'\n';
        // for(int i=0;i<n;i++){
        //     cout<<"i="<<i<<" "<<l[i]<<" "<<r[i]<<'\n';
        // }
        if(ll==rr){
            pos[ll]=now;
            ml=min(ml,ll);
            mr=max(mr,ll);
        }
        now++;
        int op;
        if((mr-ml+1)==now) op=now;
        else op=query(ml,mr);
        while(now<op){
            for(int i=ml;i<=mr;i++){
                if(pos[i]==-1){
                    pos[i]=now;
                    break;
                }
            }
            now++;
        }
        // if(l[now]>ml){
        //     l[now]=mr+1;
        //     continue;
        // }
        // if(r[now]<mr){
        //     r[now]=ml-1;
        //     continue;
        // }
        int k=query(ml,n-1);
        if(k>now) l[now]=mr+1;
        else r[now]=ml-1;
    }
    // for(int i=0;i<n;i++) cout<<pos[i]<<" ";
    for(int i=0;i<n;i++) ans.push_back(pos[i]);
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1 
10
0 1 3 2 4 5 8 6 9 7
*/