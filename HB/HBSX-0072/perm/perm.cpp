#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
void init(int c, int t) {
    
    return;
}
vector<int> perm(int n) {
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1,x=query(0,mid);
        if(!x)l=mid+1;
        else r=mid;
    }int ans=l;
    vector<int>v;queue<int>q;
    int p[30005],fl=-1,now=2;
    l=ans,r=ans;
    memset(p,0x3f,sizeof(p));p[ans]=0;
    ll ls=-1;
    while(now<n){
        int x;
        if(r==n-1)fl=0;
        else if(l==0)fl=1;
        else {x=query(l,n-1);if(x>=now){fl=1;}else fl=0;}
        ls=-1;
        if(fl){
            for(int i=0;i<=1000;i++){
                int s=min(n-1,r+(1<<i));
                x=query(l,s);ls=s;
                if(x>=now){
                    int l1=r+(i==0?0:(1<<(i-1)))+1,r1=s,g;
                    while(l1<r1){
                        int mid=(l1+r1)>>1;
                        x=(ls==mid?x:query(l,mid));
                        ls=mid;
                        if(x<now)l1=mid+1;
                        else r1=mid;
                    }p[r1]=now-1;g=(ls==r1?x:query(l,r1));
                    for(int j=r+1;j<l1;j++)q.push(j);
                    while(now<g){
                        int kk=q.front();q.pop();
                        p[kk]=++now-1;
                    }now++;r=l1;
                    break;
                }
            }
        }else{
            for(int i=0;i<=1000;i++){
                int s=max(0,l-(1<<i));
                x=query(s,r);ls=s;
                if(x>=now){
                    ll l1=s,r1=l-(i==0?0:(1<<(i-1)))-1,g;ls=-1;
                    while(l1<r1){
                        ll mid=(l1+r1+1)>>1;
                        x=(ls==mid?x:query(mid,r));
                        ls=mid;
                        if(x<now)r1=mid-1;
                        else l1=mid;
                    }p[l1]=now-1,g=(ls==l1?x:query(l1,r));
                    for(int j=l1+1;j<l;j++)q.push(j);
                    while(now<g){
                        ll kk=q.front();q.pop();
                        p[kk]=++now-1;
                    }now++;l=l1;
                    break;
                }
            }
        }
    }
    for(int i=0;i<n;i++){if(p[i]>n)p[i]=n-1;}
    for(int i=0;i<n;i++)v.push_back(p[i]);
    return v;
}