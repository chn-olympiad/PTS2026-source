#include<bits/stdc++.h>
#include "perm.h"
#define ID(x,y) ((x*30005)+y)
using namespace std;
unordered_map<int,int> mp;
int tid;
int my_query(int l,int r){
    if(mp.count(ID(l,r))) return mp[ID(l,r)];
    return mp[ID(l,r)]=query(l,r);
}
vector<int> perm(int n){
    mp.clear();
    vector<int> v(n);
    int l=0,r=n-1,mid;
    while(l<=r){
        mid=l+r>>1;
        if(!my_query(l,mid)) l=mid+1;
        else r=mid-1;
    }
    r=l;
    v[l]=0;
    if(tid>=11&&tid<=12){
        int lst=0;
        for(int i=1;i<n;i++){
            bool qy;
            if(!l) qy=1;
            else if(r==n-1) qy=0;
            else{
                if(lst){
                    if(my_query(l,n-1)>i) qy=1;
                    else qy=0;
                }
                else{
                    if(my_query(0,r)>i) qy=0;
                    else qy=1;
                }
            }
            if(qy){
                r++;
                v[r]=i;
                lst=1;
            }
            else{
                l--;
                v[l]=i;
            }
        }
        return v;
    }
    set<int> s;
    for(int i=0;i<n;i++){
        if(i!=l) s.insert(i);
    }
    int lst=0;
    for(int i=1;i<n-1;i++){
        if(my_query(l,r)>i){
            auto w=s.lower_bound(l);
            v[*w]=i;
            s.erase(w);
            continue;
        }
        bool qy;
        if(!l) qy=1;
        else if(r==n-1) qy=0;
        else{
            if(lst){
                if(my_query(l,n-1)>i) qy=1;
                else qy=0;
            }
            else{
                if(my_query(0,r)>i) qy=0;
                else qy=1;
            }
        }
        if(qy){
            int mul=1,lst=r,nw=r+1;
            while(nw<n){
                if(my_query(l,nw)>i){
                    break;
                }
                lst=nw;
                nw+=mul;
                mul<<=1;
            }
            r=lst;
            while(r+1<n){
                r++;
                if(my_query(l,r)>i){
                    break;
                }
            }
            v[r]=i;
            s.erase(r);
            lst=1;
        }
        else{
            int mul=1,lst=l,nw=l-1;
            while(nw>=0){
                if(my_query(nw,r)>i){
                    break;
                }
                lst=nw;
                nw-=mul;
                mul<<=1;
            }
            l=lst;
            while(l>0){
                l--;
                if(my_query(l,r)>i){
                    break;
                }
            }
            v[l]=i;
            s.erase(l);
            lst=0;
        }
    }
    v[*s.begin()]=n-1;
    return v;
}
void init(int c,int t){
    tid=c;
    return;
}