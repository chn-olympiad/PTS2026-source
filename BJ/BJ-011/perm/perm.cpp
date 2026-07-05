#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,n;
void init(int c, int t) {
    ::c=c;
    return;
}
struct solution1{
    vector<int> slv(){
        vector<int>emp,res(n);
        for(int i=1,lst=1;i<n;i++){
            int x=query(0,i);
            if(x==lst)emp.push_back(i);
            else {
                res[i]=lst++;
                while(lst<x)res[emp.back()]=lst++,emp.pop_back();
            }
        }
        return res;
    }
};struct solution2{
    vector<int>res;
    int l,r,mex=1;
    void opl(int x);
    void opr(int x){
        while(mex<x){
            r++;res[r]=mex++;
        }
        if(l>0){
            opl(query(0,r));
        }

    }
    vector<int> slv(){
        res.resize(n);
        l=0,r=n-1;int mid,x;
        while(l<r){
            mid=(l+r>>1);x=query(0,mid);
            if(x)r=mid;
            else l=mid+1;
        }
        l=r;x=query(0,l);
        opl(x);
        return res;
    }
};
void solution2::opl(int x){
    while(mex<x){
        l--;res[l]=mex++;
    }
    if(r<n-1){
        opr(query(l,n-1));
    }
}struct solution3{
    vector<int>res,emp;
    int l,r,mex=1;
    void opl(int x);
    void opr(int x){
        while(mex<x){
            r++;int y=query(l,r);
            if(y==mex)emp.push_back(r);
            else {
                res[r]=mex++;
                while(mex<y)res[emp.back()]=mex++,emp.pop_back();
            }
        }
        if(l>0){
            opl(query(0,r));
        }

    }
    vector<int> slv(){
        res.resize(n);
        l=0,r=n-1;int mid,x;
        while(l<r){
            mid=(l+r>>1);x=query(0,mid);
            if(x)r=mid;
            else l=mid+1;
        }
        l=r;x=query(0,l);
        opl(x);
        return res;
    }
};
void solution3::opl(int x){
    while(mex<x){
        l--;int y=query(l,r);
        if(y==mex)emp.push_back(l);
        else {
            res[l]=mex++;
            while(mex<y)res[emp.back()]=mex++,emp.pop_back();
        }
    }
    if(r<n-1){
        opr(query(l,n-1));
    }
}
std::vector<int> perm(int n) {
    ::n=n;
    if(c==9||c==10)return solution1().slv();
    if(c==11||c==12)return solution2().slv();
    return solution3().slv();
}
