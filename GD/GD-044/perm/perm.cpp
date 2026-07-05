#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
int a[30010],gr[30010],gl[30010],vi[30010];
int ak(int l,int r){
    if(l>r) return 0;
    return query(l-1,r-1);
}
vector<int>ans;
vector<int> perm(int n){
    for(int i=0;i<=n+1;i++) gl[i]=gr[i]=0,a[i]=-1,vi[i]=0;
    gr[n]=gl[1]=n;
    int p=n-1;
    while(1){
        gr[p]=ak(1,p);
        if(!gr[p]) break;
        p--;
    }
    for(int i=p;i<n;i++)
        if(gr[i]!=gr[i+1])
            a[i+1]=gr[i];
    for(int i=p+1;i>1;i--)
        gl[i]=ak(i,n);
    for(int i=p;i;i--)
        if(gl[i]!=gl[i+1])
            a[i]=gl[i+1];
    for(int i=1;i<=n;i++) if(~a[i]) vi[a[i]]=1;
    int l=1,r=n;
    for(int i=n-1,sl=n,sr=n;~i;i--){
        if(vi[i]) continue;
        while(~a[l]) sl=min(sl,a[l++]);
        while(~a[r]) sr=min(sr,a[r--]);
        assert(i>sl&&i>sr);
        if(sl>sr) a[l]=i;
        else a[r]=i;
    }
    ans=vector<int>(a+1,a+1+n);
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && perm < perm1.in