#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int n;
void init(int c,int t) {
    return;
}
int rc[N],lc[N];
vector<int> perm(int qpc){
    n=qpc;
    rc[n-1]=lc[0]=n;
    int ip=n-1;
    for(int i=n-2;i>=0;i--){
        rc[i]=query(0,i);
        if(!rc[i]) break;
        ip=i;
    }
    lc[ip]=1;
    for(int i=ip;i>0;i--) lc[i]=query(i,n-1);
    int l=ip,r=ip;
    vector<int> el,ans;
    ans.resize(n);
    ans[ip]=0;
    for(int i=1;i<n;i++){
        if(rc[r]>i&&lc[l]>i){
            int x=el.back();el.pop_back();
            ans[x]=i;
            continue;
        }
        if(rc[r]>i){
            int ql=0,qr=l-1;
            while(ql<qr){
                int mid=ql+qr+1>>1;
                if(lc[mid]>i) ql=mid;
                else qr=mid-1;
            }
            ans[ql]=i;
            for(int j=l-1;j>ql;j--) el.push_back(j);
            l=ql;
            continue;
        }else{
            int ql=r+1,qr=n-1;
            while(ql<qr){
                int mid=ql+qr>>1;
                if(rc[mid]>i) qr=mid;
                else ql=mid+1;
            }
            ans[qr]=i;
            for(int j=r+1;j<qr;j++) el.push_back(j);
            r=qr;
            continue;
        }
    }
    return ans;
}
