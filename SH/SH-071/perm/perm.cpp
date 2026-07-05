#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+9;
int C,ans[N];
void init(int c,int t){
    //freopen("perm.in","r",stdin);
    //freopen("perm.out","w",stdout);
    C=c;
}
vector<int> v;set<int> s;
vector<int> perm(int n){
    v.clear();s.clear();
    for(int i=0;i<n;i++) ans[i]=0;
    if(C<=3||(13<=C&&C<=14)){
        int ql=0,qr=n-1,res=0;
        while(ql<=qr){
            int mid=(ql+qr)>>1;
            if(query(0,mid)>0) res=mid,qr=mid-1;
            else ql=mid+1;
        }
        ans[res]=0;
        int l=res,r=res,mx=0;
        while(l>0||r<n-1){
            ql=r+1,qr=n-1,res=-1;int mmx=0;
            while(ql<=qr){
                int mid=(ql+qr)>>1;
                int ret=query(l,mid);
                if(ret>mx+1) res=mid,mmx=ret,qr=mid-1;
                else ql=mid+1;
            }
            if(res!=-1){
                ans[res]=mx+1;
                for(int i=r+1;i<res;i++) s.insert(i);
                for(int i=mx+2;i<mmx;i++){
                    auto it=s.begin();
                    s.erase(it);
                    ans[*it]=i;
                }
                r=res;
                mx=mmx-1;
                continue;
            }
            ql=0,qr=l-1,res=-1,mmx=0;
            while(ql<=qr){
                int mid=(ql+qr)>>1;
                int ret=query(mid,r);
                if(ret>mx+1) res=mid,mmx=ret,ql=mid+1;
                else qr=mid-1;
            }
            ans[res]=mx+1;
            for(int i=l-1;i>res;i--) s.insert(i);
            for(int i=mx+2;i<mmx;i++){
                auto it=s.begin();
                s.erase(it);
                ans[*it]=i;
            }
            l=res;
            mx=mmx-1;
        }
    }
    else if(9<=C&&C<=10){
        //0
        ans[0]=0;int mx=0;
        for(int i=1;i<n;i++){
            int ret=query(0,i);
            if(ret>mx+1){
                for(int j=mx+2;j<ret;j++){
                    auto it=s.begin();
                    s.erase(it);
                    ans[*it]=j;
                }
                ans[i]=mx+1;
                mx=ret-1;
            }
            else s.insert(i);
        }
    }
    else if(11<=C&&C<=12){
        //mono
        int l=0,r=n-1;
        for(int i=n-1;i;i--){
            int ret=query(l,r-1);
            if(ret==i){
                ans[r]=i;
                r--;
            }
            else{
                ans[l]=i;
                l++;
            }
        }
        ans[l]=0;
    }
    else{
        //see you again in college, Informatics...
        int ql=0,qr=n-1,res=0;
        while(ql<=qr){
            int mid=(ql+qr)>>1;
            if(query(0,mid)>0) res=mid,qr=mid-1;
            else ql=mid+1;
        }
        ans[res]=0;
        int l=res,r=res,mx=0;
        bool rflag=0;int retr=0;
        while(l>0||r<n-1){
            int ret=0;
            if(r!=n-1&&(rflag||((retr=query(l,n-1))>mx+1))){
                rflag=1;
                int i=r+1;
                for(;i<n;i++){
                    ret=query(l,i);
                    if(ret>mx+1){
                        if(ret==retr) rflag=0;
                        break;
                    }
                    s.insert(i);
                }
                for(int j=mx+2;j<ret;j++){
                    auto it=s.begin();
                    s.erase(it);
                    ans[*it]=j;
                }
                ans[i]=mx+1;
                r=i;
                mx=ret-1;
            }
            else{
                rflag=0;
                int i=l-1;
                for(;i>=0;i--){
                    ret=query(i,r);
                    if(ret>mx+1) break;
                    s.insert(i);
                }
                for(int j=mx+2;j<ret;j++){
                    auto it=s.begin();
                    s.erase(it);
                    ans[*it]=j;
                }
                ans[i]=mx+1;
                l=i;
                mx=ret-1;
            }
        }
    }
    for(int i=0;i<n;i++) v.push_back(ans[i]);
    return v;
}
