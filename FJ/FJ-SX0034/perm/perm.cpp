#include"perm.h"
#include<iostream>
#include<cstdio>
#include<vector>
#include<set>
using namespace std;
int C1;
void init(int c,int t){
    C1=c;
}
int Find0(int n){
    int l=0,r=n-1,mid;
    while(l<r){
        mid=(l+r)>>1;
        if(query(l,mid))r=mid;
        else l=mid+1;
    }
    return l;
}
std::vector<int>perm(int n){
    vector<int>ans;
    for(int i=0;i<n;i++)ans.push_back(-1);
    if(9<=C1&&C1<=10){
        int p,lst=1;
        set<int>se;
        ans[0]=0;
        for(int i=1;i<n;i++){
            p=query(0,i);
            if(p!=lst){
                ans[i]=lst;
                for(int j=lst+1;j<p;j++){
                    ans[*se.begin()]=j;
                    se.erase(se.begin());
                }
                lst=p;
            }
            else se.insert(i);
        }
        return ans;
    }
    else if(11<=C1&&C1<=12){
        int l,r;
        l=r=Find0(n);
        ans[l]=0;
        for(int i=1;i<n;i++){
            if(l==0)ans[++r]=i;
            else if(r==n-1)ans[--l]=i;
            else if(query(l-1,r)==i+1)ans[--l]=i;
            else ans[++r]=i;
        }
        return ans;
    }
    else if(13<=C1&&C1<=14){
        int l,r,lst=1;
        l=r=Find0(n);
        ans[l]=0;
        set<int>se;
        while(r-l+1<n){
            if(r==n-1||l>0&&query(0,r)!=lst){
                int l1=0,r1=l-1,mid,x1,x;
                while(l1<r1){
                    //cout<<"1:"<<l1<<' '<<r1<<endl;
                    mid=(l1+r1+1)>>1;
                    x1=query(mid,r);
                    if(x1!=lst)l1=mid;
                    else r1=mid-1;
                }
                x=query(l1,r);
                ans[l1]=lst;
                for(int i=l1+1;i<l;i++)se.insert(i);
                for(int i=lst+1;i<x;i++){
                    ans[*se.begin()]=i;
                    se.erase(se.begin());
                }
                l=l1,lst=x;
            }
            else{
                int l1=r+1,r1=n-1,mid,x1,x;
                while(l1<r1){
                    mid=(l1+r1)>>1;
                    x1=query(l,mid);
                    if(x1!=lst)r1=mid;
                    else l1=mid+1;
                }
                x=query(l,l1);
                ans[l1]=lst;
                for(int i=r+1;i<l1;i++)se.insert(i);
                for(int i=lst+1;i<x;i++){
                    ans[*se.begin()]=i;
                    se.erase(se.begin());
                }
                r=l1,lst=x;
            }
            /*cout<<l<<' '<<r<<endl;
            for(int i=0;i<n;i++)cout<<ans[i]<<' ';
            cout<<endl;*/
        }
        return ans;
    }
    else{
        int l,r,lst=1;
        l=r=Find0(n);
        ans[l]=0;
        set<int>se;
        while(r-l+1<n){
            /*cout<<l<<' '<<r<<endl;
            for(int i=0;i<n;i++)cout<<ans[i]<<" ";
            cout<<endl;*/
            if(r==n-1||l>0&&query(0,r)!=lst){
                int x=query(--l,r);
                while(x==lst){
                    se.insert(l);
                    x=query(--l,r);
                }
                ans[l]=lst;
                for(int i=lst+1;i<x;i++){
                    ans[*se.begin()]=i;
                    se.erase(se.begin());
                }
                lst=x;
            }
            else{
                int x=query(l,++r);
                while(x==lst){
                    se.insert(r);
                    x=query(l,++r);
                }
                ans[r]=lst;
                for(int i=lst+1;i<x;i++){
                    ans[*se.begin()]=i;
                    se.erase(se.begin());
                }
                lst=x;
            }
        }
        return ans;
    }
}
/*
cd /home/noilinux/FJ-SX0034/perm
g++ grader.cpp perm.cpp -o perm.o -std=gnu++14 -O2 -static
./perm.o
13 1
6
4 2 3 5 0 1

13 5
6
4 1 0 2 3 5
6
5 4 0 1 2 3
6
0 1 2 3 4 5
6
5 4 3 2 1 0
6
5 4 3 2 0 1

13 1
6
4 1 0 2 3 5
*/