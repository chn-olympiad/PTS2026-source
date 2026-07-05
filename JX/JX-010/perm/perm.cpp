#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+2;
void init(int c,int T){return ;}
vector<int> perm(int n){
    int mx=1,pre,p[N];
    vector<int> ans;
    deque<int> q;
    int l=0,r=n-1,pl,pr,pos;
    while(l<=r){
        int mid=(l+r)>>1;
        if(!query(0,mid)) l=mid+1;
        else r=mid-1,pl=pr=mid;
    }
    p[pl]=0;
    while(mx<n){
        pre=mx;
        l=0,r=pl-1,pos=-1;
        while(l<=r){
            int mid=(l+r)>>1;
            if(query(mid,pr)<mx) r=mid-1;
            else l=mid+1,pos=mid;
        }
        if(pos==-1){
            l=pr+1,r=n-1;
            while(l<=r){
                int mid=(l+r)>>1;
                if(query(pl,mid)<mx) l=mid+1;
                else r=mid-1,pos=mid;
            }
        }
        for(int i=pl-1;i>pos;i--) q.push_front(i);
        for(int i=pr+1;i<pos;i++) q.push_back(i);
        pl=max(pl,pos),pr=max(pr,pos),p[pos]=mx,mx=query(pl,pr);
        for(int i=pre+1;i<mx;i++) p[q.front()]=i,q.pop_front();
    }
    for(int i=n-1;i>=0;i--) ans.push_back(p[i]);
    return ans;
}