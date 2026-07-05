#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,n;
void init(int CCFILOVEYOU,int t){
    c=CCFILOVEYOU;
}
map<pair<int,int>,int>mp;
int Query(int l,int r){
    srand(time(0));
    l=max(0,l),r=min(n-1,r);
    if(l>r)return 0;
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
vector<int>perm(int N){
    srand(time(0));
    n=N;
    vector<int>p(n,-1);
    set<int>s;
    for(int i=0;i<n;i++)s.insert(i);
    mp.clear();
    if(c==9 || c==10){
        int cur=0,lst=1;
        p[0]=0,s.erase(0);
        for(int i=1;i<n;i++){
            if(lst>i){
                int x=*s.begin();
                p[x]=i,s.erase(x);
                continue;
            }
            while(1){
                cur++;
                if((lst=Query(0,cur))>i){
                    p[cur]=i,s.erase(cur);
                    break;
                }
            }
        }
        return p;
    }
    int l=0,r=n;
    while(l<r){
        int mid=l+r>>1;
        if(Query(l,mid))r=mid;
        else l=mid+1;
    }
    r=l;
    s.erase(l),p[l]=0;
    if(c==11 || c==12){
        int lst=1;
        for(int i=1;i<n;i++){
            if(rand()&1){
                if(r==n-1 || l>0 && (lst=Query(l-1,r))>i)p[--l]=i,s.erase(l);
                else p[++r]=i,s.erase(r);
            }
            else{
                if(!l || r<n-1 && (lst=Query(l,r+1))>i)p[++r]=i,s.erase(r);
                else p[--l]=i,s.erase(l);
            }
        }
        return p;
    }
    int lst=1;
    //cerr<<l<<endl;
    for(int i=1;i<n;i++){
        if(lst>i){
            int x=*s.upper_bound(l);
            assert(x<n);
            p[x]=i,s.erase(x);
            //cerr<<"GO:"<<i<<endl;
            continue;
        }
        if(Query(l,n-1)>i){
            while(1){
                if((lst=Query(l,++r))>i){
                    p[r]=i,s.erase(r);
                    break;
                }
            }
        }
        else{
            while(1){
                if((lst=Query(--l,r))>i){
                    p[l]=i,s.erase(l);
                    break;
                }
            }
        }
    }
    //for(int i=0;i<n;i++)cerr<<p[i]<<" \n"[i==n-1];
    return p;
}
