#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define inf 99999999999999999
#define zls rp++
#define xcy rp++
#define IOS ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
using namespace std;
void init(int c,int t){
    return ;
}
std::vector<int>perm(int n){
    bool a[30005];
    int ps[30005];
    int l=0,r=n-1,zero,op;
    memset(a,0,sizeof a);
    memset(ps,0,sizeof ps);
    std::vector<int>ans(n),tmp;
    while(l<r){
        int mid=(l+r)/2;
        op=query(l,mid);
        if(op==0)l=mid+1;
        else r=mid;
    }
    zero=l;
    ans[zero]=0;
    a[0]=1;
    l=r=zero;
    int lst=1;
    //std::cout<<"zero:"<<zero<<"\n";
    if(zero==0){
        r++;
        while(r<n){
            int op=query(0,r);
            if(op!=lst){
                a[lst]=1;
                ans[r]=lst;
                lst=op;
            }
            r++;
        }
        l=r=1;
        while(l<n&&r<n){
               while(l<n&&ans[l]!=0)l++;
               while(r<n&&a[r]==1)r++;
               if(l==n||r==n)break;
               //std::cout<<l<<' '<<r<<'\n';
               ans[l]=r;
               a[r]=1;
        }
        return ans;
    }
    bool pos;//0:left,1:right
    int lsum,rsum;
    lsum=query(0,zero),rsum=query(zero,n-1);
    pos=(lsum>1?0:1);
    while(l>=0&&r<n){
        if(l==0&&r==n-1)break;
        if(l==0&&pos==0)pos=1;
        if(r==n-1&&pos==1)pos=0;
        if(!pos){
            l--;
            int op=query(l,r);
            if(op!=lst){
                ans[l]=lst;
                a[lst]=1;
                ps[lst]-=1;
                ps[op]+=1;
                lst=op;
            }
            if(op==lsum){
                pos=1;
                rsum=query(l,n-1);
            }
        }
        else{
            r++;
            int op=query(l,r);
            if(op!=lst){
                ans[r]=lst;
                a[lst]=1;
                ps[lst]+=1;
                ps[op]-=1;
                lst=op;
            }
            if(op==rsum){
                pos=0;
                lsum=query(0,r);
            }
        }
        //std::cout<<pos<<' '<<lsum<<' '<<l<<"~"<<r<<"lst:"<<lst<<"\n";
    }
    for(int i=1;i<n;i++){ps[i]+=ps[i-1];}//std::cout<<ps[i]<<" ";}std::cout<<"\n";
    l=r=0;
    while(l<zero&&r<n){
        while(l<zero&&(ans[l]!=0||l==zero))l++;
        while(r<n&&(a[r]==1||ps[r]>0))r++;
        if(l==zero||r==n)break;
        //std::cout<<l<<' '<<r<<'\n';
        ans[l]=r;
        a[r]=1;
    }
    l=zero+1;
    r=0;
    while(l<n&&r<n){
        while(l<n&&(ans[l]!=0||l==zero))l++;
        while(r<n&&(a[r]==1||ps[r]<0))r++;
        if(l==n||r==n)break;
        //std::cout<<l<<' '<<r<<'\n';
        ans[l]=r;
        a[r]=1;
    }
    l=r=0;
    while(l<n&&r<n){
        while(l<n&&(ans[l]!=0||l==zero))l++;
        while(r<n&&a[r]==1)r++;
        if(l==n||r==n)break;
        //std::cout<<l<<' '<<r<<'\n';
        ans[l]=r;
        a[r]=1;
    }
    return ans;
}
