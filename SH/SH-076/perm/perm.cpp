#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cc,tt;
void init(int c, int t){
    cc=c;
    tt=t;
    return ;
}
const int N=3e4+10;
int f(int l,int r){
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(query(l,mid)>0)return f(l,mid);
    return f(mid+1,r);
}
bool fun(int x,int ll,int rr){
    if(query(0,rr)>x)return 0;
    return 1;
}
//int nn=0;
int ff(int x,int ll,int rr,int l,int r,bool bl){
 //   cout<<ll<<" "<<rr<<" "<<l<<r<<endl;
//    if(++nn<=10)return 0;
    if(bl==0){
        if(l==r)return l;
        int mid=(l+r)>>1;
        if(query(mid+1,rr)>x){
            return ff(x,ll,rr,mid+1,r,bl);
        }else {
            return ff(x,ll,rr,l,mid,bl);
        }
    }else{
        if(r==l)return r;
        int mid=(r+l)>>1;
        if(query(ll,mid)>x){
            return ff(x,ll,rr,l,mid,bl);
        }else {
            return ff(x,ll,rr,mid+1,r,bl);
        }
    }
}
vector<int> perm(int n){
    int a[N];
    memset(a,-1,sizeof a);
    int p=f(0,n-1);
    a[p]=0;
    //cout<<p<<endl;
    int now=0,ll=p,rr=p;
    int nxt[N],pre[N];
    for(int i=0;i<n;i++){
        nxt[i]=i+1;
        pre[i]=i-1;
    }
    nxt[p-1]=nxt[p];
    pre[p+1]=pre[p];
    while(now<n-1){
        bool bl=fun(now+1,ll,rr);
        //cout<<bl<<endl;
        int pp=ff(now+1,ll,rr,(bl==0)?0:rr+1,(bl==0)?ll-1:n-1,bl);
        
        //cout<<now+1<<" "<<pp<<endl;  
        if(bl==0){
            ll=pp;
        }else{
            rr=pp;
        }
        int lst=now+1;
        now=query(ll,rr)-1;
        a[pp]=lst;
        nxt[pre[pp]]=nxt[pp];
        pre[nxt[pp]]=pre[pp];
        int pt=ll-1;
        for(int i=lst+1;i<=now;i++){
            pt=nxt[pt];
            a[pt]=i;
            nxt[pre[pt]]=nxt[pt];
            pre[nxt[pt]]=pre[pt];
        }
    }//cout<<"fsfs"<<endl;
    vector<int>v;
    for(int i=0;i<n;i++){
        v.push_back(0);
    }
    bool fg[N];
    int cnt=0;
    for(int i=0;i<n;i++)fg[i]=1;
    for(int i=0;i<n;i++){
        v[i]=a[i];
        if(a[i]!=-1)fg[a[i]]=0;
        else cnt++;
    }
    
    int pv=0,pfg=0;
    for(int i=1;i<=cnt;i++){
        while(v[pv]!=-1)pv++;
        while(fg[pfg]!=1)pfg++;
    //    cout<<pv<<" "<<pfg<<endl;
        v[pv]=pfg;
        pv++,pfg++;
    }
    //cout<<"dsd"<<endl;
    // for(int i=0;i<n;i++){
    //     cout<<v[i]<<" ";
    // }
    return v;
}