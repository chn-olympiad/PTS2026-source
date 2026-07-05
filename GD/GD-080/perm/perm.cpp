#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
using uid=uniform_int_distribution<int>;
mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());
set<int> pos;
int pn,B,pid;
vector<int> ans;
using pii=pair<int,int>;
map<pii,int> ri;
void init(int c,int t){pid=c;return ;}
int myquery(int l,int r){
    map<pii,int>::iterator it;
    return ((it=ri.find({l,r}))!=ri.end())?((*it).second):(ri[{l,r}]=query(l,r));
}
void pushleft(int &l,int r,int &p){
    int tmp;
    while((tmp=myquery(max(0,l-B),r))<=p)
        l-=B;
    while((tmp=myquery(--l,r))<=p);
    ans[l]=p,pos.erase(l);
    if(tmp>p+1){
        set<int>::iterator it=pos.lower_bound(l);
        for(int i=p+1;i<tmp;++i){
            ans[(*it)]=i;
            it=pos.erase(it);
        }
    }
    p=tmp;
}
void pushright(int l,int &r,int &p){
    int tmp;
    while((tmp=myquery(l,min(pn-1,r+B)))<=p)
        r+=B;
    while((tmp=myquery(l,++r))<=p);
    ans[r]=p,pos.erase(r);
    if(tmp>p+1){
        set<int>::iterator it=pos.lower_bound(l);
        for(int i=p+1;i<tmp;++i){
            ans[(*it)]=i;
            it=pos.erase(it);
        }
    }
    p=tmp;
}
vector<int> perm(int n){
    if(pid==11||pid==12) B=1;
    if(pid==13||pid==14) B=2;
    if(pid<11||pid>14) B=uid(1,2)(rnd);
    ri.clear(),pos.clear();
    ans.resize(pn=n,-1);
    for(int i=0;i<n;++i) pos.insert(i);
    int l=0,r=n-1,p=1,nx=-1;
    while(l<r){
        int mid=(l+r)>>1,opt=uid(0,1)(rnd);
        (opt==0)?((myquery(0,mid)>0)?(r=mid):(l=mid+1)):((myquery(mid+1,n-1)>0)?(l=mid+1):(r=mid));
    }
    ans[l]=0,pos.erase(l);
    while(l>0||r<n-1){
        if(l==0){
            pushright(l,r,p);
            continue;
        }
        if(r==n-1){
            pushleft(l,r,p);
            continue;
        }
        if(nx!=-1){
            if(nx==0){
                int tmp=myquery(0,r);
                (tmp>p)?(nx=0,pushleft(l,r,p)):(nx=-1,pushright(l,r,p));
            }
            else{
                int tmp=myquery(l,n-1);
                (tmp>p)?(nx=1,pushright(l,r,p)):(nx=-1,pushleft(l,r,p));
            }
            nx=-1;
            continue;
        }
        int opt=uid(0,1)(rnd);
        if(opt==0){
            int tmp=myquery(0,r);
            (tmp>p)?(nx=0,pushleft(l,r,p)):(nx=-1,pushright(l,r,p));
        }
        if(opt==1){
            int tmp=myquery(l,n-1);
            (tmp>p)?(nx=1,pushright(l,r,p)):(nx=-1,pushleft(l,r,p));
        }
    }
    return ans;
}