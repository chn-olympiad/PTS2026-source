#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef pair<int,int> pii;
const int N=3e4+5;
bool vis[N];
int pos[N],jump[N];
bool specialA,specialB,specialC;
void init(int c, int t){
    if(c==9||c==10) specialA=true;
    if(c==11||c==12) specialB=true;
    if(c==13||c==14) specialC=true;
}
int find0(int l,int r){
    if(l==r) return l;
    int mid=(l+r)>>1;
    int val=query(l,mid);
    if(val==0) return find0(mid+1,r);
    else return find0(l,mid);
}
pii findupr(int tt,int mex,int l,int r,int L,int R){
    for(int i=L;i<=R;i++){
        int tmp=0;
        if((tmp=query(l,i))>tt) return make_pair(i,tmp);
    }
}
pii findupl(int tt,int mex,int l,int r,int L,int R){
    for(int i=R;i>=L;i--){
        int tmp=0;
        if((tmp=query(i,r))>tt) return make_pair(i,tmp);
    }
}
pii Cfindupr(int tt,int mex,int l,int r,int L,int R){
    // fprintf(stderr,"L = %d, R = %d, mex = %d\n",L,R,mex);
    if(L>R) return make_pair(-1,-1);
    if(L==R) return make_pair(L,mex);
    int mid=(L+R)>>1;
    int tmp=query(l,mid);
    if(tmp>tt) return findupr(tt,mex==-1?tmp:min(tmp,mex),l,r,L,mid);
    else return findupr(tt,mex,l,r,mid+1,R);
}
pii Cfindupl(int tt,int mex,int l,int r,int L,int R){
    if(L>R) return make_pair(-1,-1);
    if(L==R) return make_pair(L,mex);
    int mid=(L+R)>>1;
    int tmp=query(mid+1,r);
    if(tmp>tt) return findupl(tt,tmp,l,r,mid+1,R);
    else return findupl(tt,mex,l,r,L,mid);
}
std::vector<int> perm(int n){
    memset(vis,0,sizeof(vis));
    int p=specialA?0:find0(0,n-1);
    int l=p,r=p;
    vector<int> res(n);
    res[p]=0,vis[0]=true;
    int cnt=0,lst=specialA?n:0,llst=0;
    for(int i=1;i<n;){
        int val=0;
        if(r!=n-1){
            if(lst==0) lst=val=query(l,n-1);
            val=lst;
        }
        pii s;
        if(val>i){
            if(specialC) s=Cfindupr(i,-1,l,r,r+1,n-1);
            else if(specialB) s=findupr(i,query(l,r+1),l,r,r+1,r+1);
            else s=findupr(i,-1,l,r,r+1,n-1);
            if(s.second!=-1) val=s.second;
        } else {
            if(specialC) s=Cfindupl(i,-1,l,r,0,l-1);
            else if(specialB) s=findupl(i,query(l-1,r),l,r,l-1,l-1); 
            else s=findupl(i,-1,l,r,0,l-1);
            val=s.second;
            if(val==-1){
                if(llst==0) val=llst=query(0,r);
                else val=llst;
            }
        }
        if(s.first<l){
            res[s.first]=i,vis[i]=true;
            l=s.first,lst=0;
        } else {
            res[s.first]=i,vis[i]=true;
            r=s.first,llst=0;
        }
        pos[i]=s.first,jump[i]=val;
        i=val;
    }
    l=r=p;
    for(int i=1;i<n;i=jump[i]){
        int t=pos[i];
        if(t<l){
            for(int j=l-1;j>t;j--){
                while(vis[cnt]) cnt++;
                res[j]=cnt,vis[cnt]=true;
            }
            l=t;
        } else {
            for(int j=r+1;j<t;j++){
                while(vis[cnt]) cnt++;
                res[j]=cnt,vis[cnt]=true;
            }
            r=t;
        }
    }
    return res;
}
