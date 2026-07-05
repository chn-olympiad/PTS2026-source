#include "perm.h"
#include<bits/stdc++.h>
#define min(a,b) (a<b?a:b)
#define max(a,b) (a>b?a:b)
using namespace std;
int C,T;
int toR[30005],toL[30005],pos[30005];
typedef vector<int> vi;
stack<int> ls,rs,lft;
void init(int c,int t) {
    C=c,T=t;
}
vi perm(int n) {
    vi res=vi(n,-1);
    memset(toR,-1,sizeof toR);
    memset(toL,-1,sizeof toL);
    memset(pos,-1,sizeof pos);
    int lst=-1;
    pos[0]=n-1;
    for(int i=0;i<n-1;i++) {
        toR[i]=query(i+1,n-1);
        if(!toR[i]) {
            pos[0]=i;
            break;
        }
        if(toR[i]!=lst) {
            res[i]=toR[i],pos[toR[i]]=i;
            ls.push(toR[i]);
        }
        lst=toR[i];
    }
    res[pos[0]]=0;
    lst=-1;
    for(int i=n-1;i>pos[0];i--) {
        toL[i]=query(0,i-1);
        if(toL[i]!=lst) {
            res[i]=toL[i],pos[toL[i]]=i;
            rs.push(toL[i]);
        }
        lst=toL[i];
    }
    for(int i=n-1;i>=0;i--) {
        if(pos[i]<0) lft.push(i);
    }
    int l,r;
    l=r=pos[0];
    while(l!=0||r!=n-1) {
        if(ls.size()&&(rs.empty()||ls.top()<rs.top())) {
            int le=pos[ls.top()];
            for(int i=l-1;i>le;i--) {
                pos[lft.top()]=i,res[i]=lft.top();
                lft.pop();
            }
            l=le;
            ls.pop();
        }
        else {
            int re=pos[rs.top()];
            for(int i=r+1;i<re;i++) {
                pos[lft.top()]=i,res[i]=lft.top();
                lft.pop();
            }
            r=re;
            rs.pop();
        }
    }
    return res;
}