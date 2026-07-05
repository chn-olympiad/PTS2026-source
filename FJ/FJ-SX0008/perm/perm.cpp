#include<cstdio>
#include<vector>
#include"perm.h"
using namespace std;

int query(int l,int r);
void init(int c,int t) {}
vector<int> perm(int n) {
    int l=0,r=n-1,las=n,idx=n-1;
    vector<int> p(n);
    vector<bool> used(n);
    int cur1=query(l+1,r),cur2=query(l,r-1);
    while(l<r) {
        if(cur1==-1) cur1=query(l+1,r);
        if(cur2==-1) cur2=query(l,r-1);
        if(cur1>cur2) {
            int cur=cur1; cur1=-1;
            if(cur<las) {
                p[l++]=las=cur,used[cur]=1;
            } else {
                while(used[idx]) idx--;
                p[l++]=idx,used[idx]=1;
            }
        } else {
            int cur=cur2; cur2=-1;
            if(cur<las) {
                p[r--]=las=cur,used[cur]=1;
            } else {
                while(used[idx]) idx--;
                p[r--]=idx,used[idx]=1;
            }
        }
    }
    p[l]=0,used[0]=1;
    return p;
}