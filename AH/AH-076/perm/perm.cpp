#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,N;
int p0,p1,a[30005];
unordered_map<int,bool> b;
unordered_map<int,int> mp;
struct P1{
    int k,x,vl,vr;
};
vector<P1> tmp;
vector<int> ans;
void init(int c, int t) {
    C=c;
    return;
}
void ini(){
    for(int i=0;i<=30000;i++)a[i]=-1;
    tmp.clear();
    ans.clear();
    b.clear();
    mp.clear();
}
int q(int l,int r){
    if(l>r)swap(l,r);
    int p=l*(N+1)+r;
    if(b[p])return mp[p];
    b[p]=1;
    return mp[p]=query(l,r);
}
int search0(){
    int l=0,r=N;
    while(l<r){
        int mid=(l+r)/2;
        if(q(l,mid))r=mid;
        else l=mid+1;
    }
    return l;
}
int search1(){
    int l,r;
    if(p0==N||p0&&q(0,p0)>1){
        l=0,r=p0-1;
        while(l<r){
            int mid=(l+r+1)/2;
            if(q(mid,p0)>1)l=mid;
            else r=mid-1;
        }
    }else{
        l=p0+1,r=N;
        while(l<r){
            int mid=(l+r)/2;
            if(q(p0,mid)>1)r=mid;
            else l=mid+1;
        }
    }
    return l;
}
int searchx(int x){
    int l,r,t;
    if(p1==N||p0&&q(0,p1)>x){
        l=0,r=p0-1;
        while(l<r){
            int mid=(l+r+1)/2;
            if(q(mid,p1)>x)l=mid;
            else r=mid-1;
        }
        t=q(l,p1);
        tmp.push_back({0,l,x,x});
        tmp.push_back({0,l+1,x+1,t-1});
        p0=l;
    }else{
        l=p1+1,r=N;
        while(l<r){
            int mid=(l+r)/2;
            if(q(p0,mid)>x)r=mid;
            else l=mid+1;
        }
        t=q(p0,l);
        tmp.push_back({0,l,x,x});
        tmp.push_back({1,l-1,x+1,t-1});
        p1=l;
    }
    return t;
}
vector<int> perm(int n) {
    ini();
    N=n-1;
    p0=search0();
    p1=search1();
    tmp.push_back({0,p0,0,0});
    tmp.push_back({0,p1,1,1});
    if(p0>p1)swap(p0,p1);
    int tp=q(p0,p1);
    tmp.push_back({0,p0+1,2,tp-1});
    while(tp<=N){
        tp=searchx(tp);
    }
    for(int i=0;i<tmp.size();i++){
        if(!tmp[i].k){
            for(int j=tmp[i].x;j<=N&&tmp[i].vl<=tmp[i].vr;j++){
                if(a[j]==-1){
                    a[j]=tmp[i].vl++;
                }
            }
        }else{
            for(int j=tmp[i].x;j>=0&&tmp[i].vl<=tmp[i].vr;j--){
                if(a[j]==-1){
                    a[j]=tmp[i].vl++;
                }
            }
        }
    }
    for(int i=0;i<=N;i++){
        ans.push_back(a[i]);
    }
    return ans;
}
