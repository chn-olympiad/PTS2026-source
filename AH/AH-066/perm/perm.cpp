#include<iostream>
#include<cstring>
#include<cstdio>
#include "perm.h"
using namespace std;
int C,dl,dr,N;
void init(int c, int t){
    C=c;
    return ;
}
struct node{
    int l,r;
}fin[30010];
int look_for(int g){
    int l,r;
    if(query(0,dr)>g){
        l=0,r=dl-1;
        while(l<r){
            int mid=(l+r+1)/2;
    //        cout<<mid<<" "<<dr<<endl;
            if(query(mid,dr)>g){
                l=mid;
            } else {
                r=mid-1;
            }
        }
        l=-l-1;
    } else {
        l=dr+1,r=N-1;
        while(l<r){
            int mid=(l+r)/2;
          //  cout<<dl<<" "<<mid<<endl;
            if(query(dl,mid)>g){
                r=mid;
            } else {
                l=mid+1;
            }
        }
    }
    return l;
}
vector<int> perm(int n){
        N=n;
    if(C==11||C==12){
        int p,a[30010];
        memset(a,0,sizeof(a));
        vector<int> g;
        g.clear();
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)/2;
            if(query(l,mid)>0) r=mid;
            else l=mid+1;
        }
        p=l;
        while(!(l==0&&r==n-1)){
            if(r==n){
                while(l>0){
                    l--;
                    a[l]=n-l-1;
                }
                break;
            }
            if(l==0){
                while(r<n-1){
                    r++;
                    a[r]=r;
                }
                break;
            }
            r++;
            while(l>=0&&r<n){
                int t=query(l,r);
                if(t==r-l+1) break;
                else a[--l]=t;
            }
            a[r]=r-l;
        }
        for(int i=0;i<n;i++){
            g.push_back(a[i]);
        }
        return g;
    }
    int a[30010];
    memset(a,0x3f,sizeof(a));
    vector<int> g;
    g.clear();
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;

        if(query(l,mid)>0) r=mid;
        else l=mid+1;
    }
    fin[0].l=fin[0].r=l;
    dl=dr=l;
    fin[1].l=look_for(1);
    if(fin[1].l<0){
        fin[1].r=fin[1].l=-fin[1].l-1;
        dl=fin[1].l;
    } else {
        fin[1].r=dr=fin[1].l;
    }
    int las=query(dl,dr),cnt=0;
    for(int i=2;i<n;i++){
          //  cout<<dl<<" "<<dr<<endl;
        if(las>i){
            fin[i].l=dl+1,fin[i].r=dr-1;
            continue;
        }
        int t=look_for(i);
        if(t<0){
            dl=fin[i].l=fin[i].r=-t-1;
        } else {
            dr=fin[i].l=fin[i].r=t;
        }
        if(i!=n-1) las=query(dl,dr);
    }
    for(int i=0;i<n;i++){
      //  cout<<fin[i].l<<" "<<fin[i].r<<endl;
        if(fin[i].l==fin[i].r){
            a[fin[i].l]=i;
        }
    }
    for(int i=0;i<n;i++){
        if(fin[i].l!=fin[i].r){
            for(int j=fin[i].l;j<=fin[i].r;j++){
                if(a[j]==0x3f3f3f3f){
                    a[j]=i;
                    break;
                }
            }
        }
    }
    for(int i=0;i<n;i++){
        g.push_back(a[i]);
    }
    return g;
}
