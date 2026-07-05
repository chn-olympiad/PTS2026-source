#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
int n,a[N],now_mex,np,l,r,z_op,mx_q[N],zmid;
vector<int>ans;
int query(int l,int r);
int qury(int l, int r){
    return query(l-1,r-1);
}
void go_l(){
    for(int i=l-1;i>0;i--){
        int z=qury(i,r);
        if(z>now_mex){
            np=now_mex;
            now_mex=z;
            l=i;
            break;
        }
    }
    a[l]=np;
    np++;
    for(int i=r;i>=l;i--){
        if(np>=now_mex) break;
        if(a[i]==-1)
            a[i]=np,np++;
    }
    return;
}
void go_r(){
    for(int i=r+1;i<=n;i++){
        int z=qury(l,i);
        if(z>now_mex){
            np=now_mex;
            now_mex=z;
            r=i;
            break;
        }
    }
    a[r]=np;
    np++;
    for(int i=l;i<=r;i++){
        if(np>=now_mex) break;
        if(a[i]==-1)
            a[i]=np,np++;
    }
    return;
}
vector<int> perm(int len){
    n=len;
    for(int i=1;i<=n+1;i++)
        a[i]=-1,mx_q[i]=0;
    ans.clear();
    int mid=n/2;
    zmid=qury(1,mid);
    // mx_q[mid]=zmid;
    if(zmid==0){
        l=mid+1,r=n;
        while(l<r){
            mid=(l+r)>>1;
            mx_q[mid]=qury(1,mid);
            if(mx_q[mid]>0)
                r=mid;
            else
                l=mid+1;
        }
    }
    else{
        l=1,r=mid;
        while(l<r){
            mid=(l+r+1)>>1;
            mx_q[mid]=qury(mid,n);
            if(mx_q[mid]>0)
                l=mid;
            else
                r=mid-1;
        }
    }
    // if(zmid!=0){
    //     for(int i=1;i<=n;i++)
    //         mx_q[i]=max(mx_q[i],mx_q[i-1]);
    // }
    // else{
    //     for(int i=n;i>0;i--)
    //         mx_q[i]=max(mx_q[i],mx_q[i+1]);
    // }
    a[l]=0;
    np=1;now_mex=1;
    // for(int i=0;i<n;i++)
    //     ans.push_back(i);
    // return ans;
    int tot=0;
    while(now_mex<n){
        // if(tot>20000)
         
            // break;
        // tot++;
        // cout<<"case:"<<l<<' '<<r<<' '<<now_mex<<'\n';
        if(l==1)
            go_r();
        else if(r==n)
            go_l();
        else if(zmid==0){
            if(mx_q[r]==0)
                mx_q[r]=qury(1,r);
            if(mx_q[r]<=now_mex)
                go_r();
            else
                go_l();
        }
        else{
            if(mx_q[l]==0)
                mx_q[l]=qury(l,n);
            if(mx_q[l]<=now_mex)
                go_l();
            else
                go_r();
        }
    }
    for(int i=1;i<=n;i++)
        ans.push_back(a[i]);
    return ans;
}
void init(int c,int t){
    // freopen("perm.in","r",stdin);
    // freopen("perm.out","w",stdout);
    return;
}