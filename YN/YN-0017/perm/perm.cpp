#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int fl=0;
void init(int c, int t){
    fl=c;
}
std::vector<int> perm(int n){
priority_queue<pair<int,pair<int,int>>>pq;
priority_queue<pair<int,int>>pq1;
vector<int>res;
if(fl==11||fl==12){
int val=0;
    int l=0,r=n-1,lmax=0,rmax=0,ans=0;
    if(fl==9||fl==10){
        ans=0;
    }
    else{
    while(l<=r){
        int mid=l+r>>1;
        if(query(l,mid)>val){
            r=mid-1;
            ans=mid;
        }else{
        l=mid+1;
        }
    }
    }
    val++;
    lmax=rmax=ans;
    pq.push({-ans,{-ans,0}});
    while(val<n){
        int x=0;
        if(lmax>0)x=query(0,rmax);
        if(lmax>0&&x>val){
            while(val<x){
                pq.push({-lmax+1,{-lmax+1,val}});
            lmax--;
            val++;
            }
        if(val<n){
        pq.push({-rmax-1,{-rmax-1,val}});
        rmax++;
        val++;
        }
        }else{
                pq.push({-rmax-1,{-rmax-1,val}});
            rmax++;
        val++;
        }
    }

for(int i=0;i<n;i++){
        while(!pq.empty()&&-pq.top().first<=i){
            pq1.push({pq.top().second.first,pq.top().second.second});
            pq.pop();
        }
        res.push_back(pq1.top().second);
        pq1.pop();
}
}else{
int val=0;
    int l=0,r=n-1,lmax=0,rmax=0,ans=0;
    if(fl==9||fl==10){
        ans=0;
    }
    else{

    while(l<=r){
        int mid=l+r>>1;
        if(query(l,mid)>val){
            r=mid-1;
            ans=mid;
        }else{
        l=mid+1;
        }
    }
    }
    lmax=rmax=ans;
    pq.push({-ans,{-ans,0}});
    val++;
while(val<n){
    l=0,r=n-1;
    int x;
    if(lmax!=0&&query(0,rmax)>val){
        l=0,r=lmax-1;
        while(l<=r){
        int mid=l+r>>1;
        int y=query(mid,rmax);
        if(y>val){
            l=mid+1;
            ans=mid;
            x=y;
        }else{
        r=mid-1;
        }
        }
        pq.push({-ans,{-ans,val}});
        val++;
        while(val<x){
            pq.push({-ans-1,{-rmax+1,val}});
            val++;
        }
        lmax=ans;
    }else{
        l=rmax+1,r=n-1;
        while(l<=r){
        int mid=l+r>>1;
        int y=query(lmax,mid);
        if(y>val){
            r=mid-1;
            ans=mid;
            x=y;
        }else{
            l=mid+1;
        }
        }
        pq.push({-ans,{-ans,val}});
        val++;
        while(val<x){
            pq.push({-lmax-1,{-ans+1,val}});
            val++;
        }
        rmax=ans;
    }
}
for(int i=0;i<n;i++){
        while(!pq.empty()&&-pq.top().first<=i){
            pq1.push({pq.top().second.first,pq.top().second.second});
            pq.pop();
        }
        res.push_back(pq1.top().second);
        pq1.pop();
}
}
return res;
}
