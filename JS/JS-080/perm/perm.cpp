//77+eps/ll
#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int Cs;
void init(int c, int t) {
    Cs=c;
    return;
}
int zer(int n){
    if(Cs==9||Cs==10)return 0;
    int l=0,r=n-1;
    while(l^r){
        int m=(l+r)/2;
        int v=query(0,m);
        if(v)r=m;
        else l=m+1;
    }
    return l;
}
vector<int> worka(int n){
    vector<int> v(n,-1);
    set<int> st;
    v[0]=0;
    for(int i=1;i<n;i++)st.insert(i);
    int las=1;
    for(int i=1;i<n;i++){
        int cur=query(0,i);
        if(cur>las)v[i]=las,las=cur,st.erase(v[i]);
    }
    for(int i=1;i<n;i++)
        if(v[i]==-1)
            v[i]=*st.begin(),st.erase(v[i]);
    return v;
}
vector<int> workb(int n){
    int zp=zer(n);
    int curl=zp,curr=zp;
    vector<int> v(n,-1);
    v[zp]=0;
    for(int t=0;t<n-1;t++){
        if(!curl){
            curr++,v[curr]=t+1;
            continue;
        }
        if(curr==n-1){
            curl--,v[curl]=t+1;
            continue;
        }
        int g=query(curl-1,curr);
        if(g==t+2)curl--,v[curl]=t+1;
        else curr++,v[curr]=t+1;
    }
    return v;
}
vector<int> workc(int n){
    int zp=zer(n);
    int curl=zp,curr=zp,las=1;
    vector<int> v(n,-1);
    v[zp]=0;
    int g=0;
    while(las<n){
        int dir;
        if(curl==0)dir=1;
        else if(curr==n-1)dir=0;
        else{
            int v=query(0,curr);
            if(v==las)dir=1;
            else dir=0;
        }
        if(dir){
            int l=curr+1,r=n-1;
            while(l^r){
                int m=(l+r)/2,v=query(curl,m);
                if(v==las)l=m+1;
                else r=m;
            }
            int val=query(curl,l);
            curr=l;
            
            
            v[l]=las;
            set<int> dif;
            for(int i=las+1;i<val;i++)dif.insert(i);
            for(int i=curl;i<=curr;i++){
                if(dif.empty())break;
                if(v[i]==-1)v[i]=*dif.begin(),dif.erase(v[i]);
            }
            las=val;
        }else{
            int l=0,r=curl-1;
            while(l^r){
                int m=(l+r+1)/2,v=query(m,curr);
                if(v==las)r=m-1;
                else l=m;
            }
            int val=query(l,curr);
            curl=l;
            v[l]=las;
            set<int> dif;
            for(int i=las+1;i<val;i++)dif.insert(i);
            for(int i=curl;i<=curr;i++){
                if(dif.empty())break;
                if(v[i]==-1)v[i]=*dif.begin(),dif.erase(v[i]);
            }
            las=val;
        }
        g++;
    }
    return v;
}
vector<int> workd(int n){
    int zp=zer(n);
    int curl=zp,curr=zp,las=1;
    vector<int> v(n,-1);
    v[zp]=0;
    set<int> ept;
    for(int i=0;i<n;i++)
        if(i^zp)
            ept.insert(i);
    while(las^n){
        int dir;
        if(curl==0)dir=1;
        else if(curr==n-1)dir=0;
        else{
            int v=query(0,curr);
            if(v==las)dir=1;
            else dir=0;
        }
        vector<int> add,bdd;
        int val=0;
        if(dir){
            for(int i=curr+1;i<n;i++){
                int d=query(curl,i);
                if(d==las)continue;
                val=d,curr=i,v[i]=las,ept.erase(i);
                break;
            }
        }else{
            for(int i=curl-1;~i;i--){
                int d=query(i,curr);
                if(d==las)continue;
                val=d,curl=i,v[i]=las,ept.erase(i);
                break;
            }
        }
        for(int i=las+1;i<val;i++)add.push_back(i);
        auto it=ept.lower_bound(curl);
        for(int _:add){
            v[*it]=_,bdd.push_back(*it),it++;
        }
        for(int p:bdd)
            ept.erase(p);
        las=val;
    }
    return v;
}
vector<int> perm(int n) {
    if(Cs==9||Cs==10)return worka(n);
    if(Cs==11||Cs==12)return workb(n);
    if(Cs==13||Cs==14)return workc(n);
    return workd(n);
}
