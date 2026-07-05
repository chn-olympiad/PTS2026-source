#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return ;
}
map<pair<int,int>,int> mp;
int quer(int l,int r){
    if(mp.find({l,r})==mp.end())return (mp[{l,r}]=query(l,r));
    else return mp[{l,r}];
}
int ans[30010];
vector<int> perm(int n){
    mp.clear();
    for(int i=0;i<n;i++)ans[i]=-1;
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        if(quer(l,mid))r=mid;
        else l=mid+1;
    }
    ans[l]=0;
    int now=1;
    while(l>0 && r<n-1){
        if(quer(l,n-1)>now){
            int tmp;
            r++;
            while((tmp=quer(l,r))==now)r++;
            ans[r]=now;
            int yy=tmp-1,rr=r-1;
            while(yy!=now){
                if(ans[rr]==-1){
                    ans[rr]=yy;
                    yy--;
                }
                rr--;
            }
            now=tmp;
        }else{
            int tmp;
            l--;
            while((tmp=quer(l,r))==now)l--;
            ans[l]=now;
            int yy=tmp-1,rr=l+1;
            while(yy!=now){
                if(ans[rr]==-1){
                    ans[rr]=yy;
                    yy--;
                }
                rr++;
            }
            now=tmp;
        }
    }
    while(r<n-1){
        r++;
        int tmp;
        if((tmp=quer(l,r))!=now){
            ans[r]=now;
            int yy=tmp-1,rr=r-1;
            while(yy!=now){
                if(ans[rr]==-1){
                    ans[rr]=yy;
                    yy--;
                }
                rr--;
            }
            now=tmp;
        }
    }
    while(l>0){
        l--;
        int tmp;
        if((tmp=quer(l,r))!=now){
            ans[l]=now;
            int yy=tmp-1,rr=l+1;
            while(yy!=now){
                if(ans[rr]==-1){
                    ans[rr]=yy;
                    yy--;
                }
                rr++;
            }
            now=tmp;
        }
    }
    vector<int> aans;
    for(int i=0;i<n;i++)aans.push_back(ans[i]);
    return aans;
}