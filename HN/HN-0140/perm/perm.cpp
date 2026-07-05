#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define debug(a) cout<<#a<<"="<<a<<"\n";
using namespace std;
const long long N=2e5+7;
int id,l,r,i,la,BB=3,B;
vector<int> ans,g;
void init(int c, int t){
    id=c;
    return;
}
void L(int n){
    B=BB;
    while(l){
        B=min(B,l);
        l-=B;
        la=query(l,r);
        if(la!=i){
            if(B==1) break;
            l+=B;
            B=1;
            continue;
        }
        rep(j,l,l+B-1) g.push_back(j);
    }
    ans[l]=i;
    i++;
}
void R(int n){
    B=BB;
    while(r<n){
        B=min(B,n-1-r);
        r+=B;
        la=query(l,r);
        if(la!=i){
            if(B==1) break;
            r-=B;
            B=1;
            continue;
        }
        rep(j,r-B+1,r) g.push_back(j);
    }
    ans[r]=i;
    i++;
}
vector<int> perm(int n){
    ans.resize(n,0);
    int ll=0,rr,l2,r2;
    l=0,r=n-1;
    if(id>=11&&id<=12){
        BB=1;
    }
    if(id>=9&&id<=10){
        l=r=0;
        BB=1;
    }
    else{
        while(l<r){
            int mid=(l+r)/2;
            int x=query(0,mid);
            if(x!=0){
                r=mid;
                ll=x;
            }
            else l=mid+1;
        }    
    }
    l2=r2=l;
    ans[l]=0;
    rr=query(l,n-1);
    g.clear();
    i=la=1;
    while(i!=n){
        if(id>=11&&id<=12){
            if(l==0){
                r++;
                ans[r]=i;
                i++;
                continue;
            }
            if(r==n-1){
                l--;
                ans[l]=i;
                i++;
                continue;
            }
            int x=query(l-1,r);
            if(x!=i){
                l--;
                ans[l]=i;
                i++;
            }
            else{
                r++;
                ans[r]=i;
                i++;
            }
            continue;
        }
        if(i<la){
            ans[g.back()]=i;
            g.pop_back();
            i++;
            continue;
        }
        if(r2==l&&rr>i){
            R(n);
            continue;
        }
        if(l2==r&&ll>i){
            L(n);
            continue;
        }
        if(l2!=r){
            ll=query(0,r);
            l2=r;
            L(n);
            continue;
        }
        if(r2!=l){
            rr=query(l,n-1);
            r2=l;
            R(n);
            continue;
        }
    }
    return ans;
}