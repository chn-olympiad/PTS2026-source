
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int id;
void init(int c, int t) {
    if(c<=3)id=1;
    if(c>=4&&c<=8)id=2;
    if(c>=9&&c<=10)id=3;
    if(c>=11&&c<=12)id=4;
    if(c>=13&&c<=14)id=5;
    if(c>=15&&c<=20)id=6;
    return;
}

std::map<pair<int,int>,int>ma,vis;
int lmc(int l,int r){
    if(vis[make_pair(l,r)]==1)return ma[make_pair(l,r)];
    else{
        vis[make_pair(l,r)]=1;
        ma[make_pair(l,r)]=query(l,r);
        return ma[make_pair(l,r)];
    }
}
int get0(int n){
    if(id==3)return 0;
    int l=0,r=n-1,mid=0,res=0;
    while(l<=r){
        mid=(l+r)>>1;
        if(lmc(0,mid)){
            res=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    return res;
}
queue<int>rest;
vector<int> perm(int n) {
    vector<int>pp(n);
    for(int i=0;i<n;i++)pp[i]=-1;
    ma.clear();vis.clear();
    while(rest.size())rest.pop();
    int nowl=get0(n);int nowr=nowl;
    pp[nowl]=0;
    int need=1;
    while(nowl!=0||nowr!=n-1){
        if(lmc(nowl,n-1)>need){
            while(lmc(nowl,nowr)<=need){
                if(pp[nowr]<0)rest.push(nowr);
                nowr++;
            }
            pp[nowr]=need;
            for(int i=need+1;i<lmc(nowl,nowr);i++){
                pp[rest.front()]=i;
                rest.pop();
            }
            need=lmc(nowl,nowr);
        }
        else{
            while(lmc(nowl,nowr)<=need){
                if(pp[nowl]<0)rest.push(nowl);
                nowl--;
            }
            pp[nowl]=need;
            for(int i=need+1;i<lmc(nowl,nowr);i++){
                pp[rest.front()]=i;
                rest.pop();
            }
            need=lmc(nowl,nowr);
        }
    }
    return pp;
}
