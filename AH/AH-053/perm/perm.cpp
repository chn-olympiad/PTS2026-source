/*#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,x,y) for(int i=x;i<=y;i++)
using namespace std;
int a[1145141];
int id0;
int n;
int tt[303303];
void init(int c,int t) {
    for(int i=0;i<=30000;i++) {
        a[i]=-1;
        tt[i]=0;
    }
   // cerr<<1;
    id0=-1;
    return ;
} 
int btd(int x) {
    int y=n;
    rep(i,0,n-1) {
        if(tt[i]==0&&i>=x) y=min(y,i);
    }
    return y;
}
void solve(int l,int r,int nw){
    // cout<<l<<' '<<r<<' '<<nw<<endl;
    if(l==0&&r==n-1) return ;
    int L=0,R=l-1;
    while(L<R) {
        int mid=(L+R+1)/2;
        if(query(mid,r)!=nw) L=mid;
        else R=mid-1;
    }
    int x=query(L,r);
    if(x!=nw) {
            while(tt[nw]) nw++;
        a[L]=nw;
        // cout<<"fuzhi"<<L<<' '<<nw<<endl;
        tt[nw]=1;
        // for(int i=L+1;i<l;i++) {
        //         if(a[i]!=-1) continue;
        //     while(tt[nw]) nw++;
        //     a[i]=nw;
        //     tt[nw]=1;
        //     nw++;
        //     if(nw==x) break;
        // }
        solve(L,r,x);
    } else {
        int L=r+1,R=n-1;
        while(L<R) {
            int mid=(L+R)/2;
            if(query(l,mid)!=nw) R=mid;
            else L=mid+1;
        }
        int x=query(l,L);
    // cout<<"???"<<L<<' '<<x<<' '<<nw<<endl;
    // if(L>=n) L=n-1;
        if(x!=nw) {
            while(tt[nw]) nw++;
            a[L]=nw;
            tt[nw]=1;
            // for(int i=r+1;i<L;i++) { 
            //     if(a[i]!=-1) continue;
            //     while(tt[nw]) nw++;
            //     a[i]=nw;
            //     tt[nw]=1;
            //     nw++;
            //     if(nw==x) break; 
            // }
            solve(l,R,x);
        }
    }
    return ;
}

std::vector<int> perm(int N) {
    // init();
    memset(a,-1,sizeof(a));
    memset(tt,0,sizeof(tt));
    // cout<<"???"<<tt[1]<<tt[2]<<a[1]<<a[2]<<endl;
    n=N;
    
    int l=1,r=n;
    while(l<r) {
        int mid=(l+r)/2;
        if(query(0,mid-1)>=1) r=mid;
        else l=mid+1;
    }
    //现在 a[l]=0
    a[l-1]=0;
    id0=l-1;
    tt[0]=1;
    // cout<<l-1<<'\n';
    solve(id0,id0,1);
    std::vector<int>ans;
    int nw=0;
    rep(i,0,n-1) {
        if(a[i]==-1) {
            while(tt[nw]) nw++;
            a[i]=nw;
            tt[nw]=1;
        }
    }
    // rep(i,0,n-1) {
    //     std::cout<<a[i]<<' ';
    // }
    // std::cout<<'\n';
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}//query(l,r)

*/

#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,x,y) for(int i=x;i<=y;i++)
using namespace std;
int a[1145141];
int id0;
int n;
int tt[303303];
void init(int c,int t) {
    for(int i=0;i<=30000;i++) {
        a[i]=-1;
        tt[i]=0;
    }
   // cerr<<1;
    id0=-1;
    return ;
} 
int btd(int x) {
    int y=n;
    rep(i,0,n-1) {
        if(tt[i]==0&&i>=x) y=min(y,i);
    }
    return y;
}
void solve(int l,int r,int nw){
    // cout<<l<<' '<<r<<' '<<nw<<endl;
    if(l==r) {
        // a[l]=btd(0);
        return ;
    }
    int x=query(l,r-1),y=query(l+1,r);
    if(x>y) {
        //r
        a[r]=btd(x);
        tt[a[r]]=1;
        solve(l,r-1,x);
    } else {
        a[l]=btd(y);
        tt[a[l]]=1;
        solve(l+1,r,x);
    }
}

std::vector<int> perm(int N) {
    // init();
    memset(a,-1,sizeof(a));
    memset(tt,0,sizeof(tt));
    // cout<<"???"<<tt[1]<<tt[2]<<a[1]<<a[2]<<endl;
    n=N;
    
    int l=1,r=n;
    while(l<r) {
        int mid=(l+r)/2;
        if(query(0,mid-1)>=1) r=mid;
        else l=mid+1;
    }
    //现在 a[l]=0
    a[l-1]=0;
    id0=l-1;
    tt[0]=1;
    // cout<<l-1<<'\n';
    solve(0,n-1,n);
    std::vector<int>ans;
    // rep(i,0,n-1) {
    //     std::cout<<a[i]<<' ';
    // }
    // std::cout<<'\n';
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}//query(l,r)

