#include "perm.h"
#include<vector>
#include<iostream>
#include<cstdio>
#define N 100005
using namespace std;
int ans[N],b[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> g;
    g.clear();
    for(int i=0;i<n;i++) ans[i]=b[i]=-1;
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        if(query(l,mid)) r=mid;
        else l=mid+1;
    }
    ans[l]=0,b[0]=l;
//    printf("ans[ %d ] = %d\n",l,0);
//    cout<<"QAQ  "<<l<<endl;
    int id=1,lx=l,rx=l;
    while(id<n){
   //     cout<<lx<<" "<<rx<<" "<<id<<endl;
        int fl=0;
        if(rx==n-1) fl=1;
        if(lx==0) fl=2;
        if(fl==0){
            if(query(0,rx)>id) fl=1;
            else fl=2;
        }
        if(fl==1){
            int lq=0,rq=lx-1;
            while(lq<rq){
                int mmid=(lq+rq+1)/2;
                if(query(mmid,rx)>id) lq=mmid;
                else rq=mmid-1;
            }
            int i=lq;
            int y=query(i,rx);
            for(int j=i+1,k=id+1;j<rx&&k<y;j++){
               if(ans[j]==-1){
   //                 printf("ans[ %d ] = %d\n",j,k);
                    ans[j]=k,b[k]=j;
                    k++;
               }
            }
            lx=i;
  //          printf("ans[ %d ] = %d\n",lx,id);
            ans[lx]=id,b[id]=lx;
            id=y;
        }else{
            int lq=rx+1,rq=n;
            while(lq<rq){
                int mmid=(lq+rq)/2;
                if(query(lx,mmid)>id) rq=mmid;
                else lq=mmid+1;
            }
            int i=lq;
            int y=query(lx,i);
            for(int j=i-1,k=id+1;j>lx&&k<y;j--){
    //            cout<<lx<<" "<<y<<" "<<j<<" "<<k<<" "<<ans[j]<<endl;
                if(ans[j]==-1){
                    ans[j]=k,b[k]=j;
    //                printf("ans[ %d ] = %d\n",j,k);
                    k++;
                }
    //            cout<<"QAQ";
            }
            rx=i;
            ans[rx]=id,b[id]=rx;
  //          printf("ans[ %d ] = %d\n",rx,id);
            id=y;
        }
    }
  //  for(int i=0;i<n;i++) cout<<ans[i]<<" ";
 //   cout<<endl;
  //  for(int j=0;j<n;j++) cout<<b[j]<<" ";
  //  cout<<endl;
    for(int i=0,j=0;i<n&&j<n;i++,j++){
        while(i<n&&ans[i]!=-1) i++;
        while(j<n&&b[j]!=-1) j++;
        if(i<n&&j<n) ans[i]=j,b[j]=i;
    }
    for(int i=0;i<n;i++){
        g.push_back(ans[i]);
    }
    return g;
}
