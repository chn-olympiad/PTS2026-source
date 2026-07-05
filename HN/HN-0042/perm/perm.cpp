#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int p[N],tmp[N],don[N],cnt,pos[N],clu=0,Z=0;
bool usd[N];int the=0;
struct node{
    int val,l,r;
    bool operator<(const node &o)const{return val<o.val;}
}af[N];
void init(int c, int t) {
    return;
}
int PRE[N],SUF[N];
std::vector<int> perm(int n) {
    for(int i=0;i<n;++i)tmp[i]=-1,usd[i]=0,PRE[i]=SUF[i]=0;
    Z=n-1;SUF[0]=PRE[n-1]=n;
        cnt=0;
        for(int i=1;i<n;++i){
            SUF[i]=query(i,n-1);
            if(!SUF[i]){Z=i-1;break;}
        }
        for(int i=Z;i<n-1;++i)PRE[i]=query(0,i);
        tmp[0]=SUF[1];
        tmp[n-1]=PRE[n-2];
        for(int i=n-2;i>0;--i)if(PRE[i-1]!=PRE[i])tmp[i]=PRE[i-1];
        for(int i=1;i<=n-2;++i)if(SUF[i+1]!=SUF[i])tmp[i]=SUF[i+1];
        the=0;clu=0;
        for(int i=0;i<n;++i){
            if(tmp[i]!=-1)usd[tmp[i]]=1,pos[++the]=i;
        }
       for(int i=1;i<the;++i){
           if(pos[i]+1<pos[i+1])af[++clu]=(node){max(tmp[pos[i]],tmp[pos[i+1]]),pos[i]+1,pos[i+1]-1};
       }
       sort(af+1,af+1+clu);
       int cur=1,hnd=0;
       for(int val=0;val<n;++val)if(!usd[val]){
           if(val>af[cur].val){
               tmp[af[cur].l+hnd]=val;
               ++hnd;
               if(af[cur].l+hnd>af[cur].r)++cur,hnd=0;
           }
       }
       vector<int>ans;
       for(int i=0;i<n;++i)ans.push_back(tmp[i]);
    return ans;
}
