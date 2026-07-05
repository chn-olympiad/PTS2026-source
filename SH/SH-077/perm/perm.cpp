#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int C,T,n,a[30303],c[30303],cnt,d[30303],c1,num,vis[30303];
struct Pl{
    int x,l,r;
}b[30303];
void init(int c,int t){
    C=c,T=t;
}
vector<int>perm(int n){
    vector<int>ans(n);
    int zero=1;
    cnt=c1=num=0;memset(b,0,sizeof b);memset(c,0,sizeof c);memset(d,0,sizeof d);memset(vis,0,sizeof vis);
    for(int i=1;i<n;i++){
        a[i-1]=query(i,n-1);
        vis[a[i-1]]=1;
        if(a[i-1]==0){
            zero=i-1;
            break;
        }
    }for(int i=n-2;i>=zero;i--){
        a[i+1]=query(0,i);
        vis[a[i+1]]=1;
    }
    for(int i=0;i<=zero;i++){
        if(i==0||a[i]!=a[i-1]){
            c[++cnt]=i;
            ans[i]=a[i];
        }
    }for(int i=n-1;i>=zero;i--){
        if(i==n-1||a[i]!=a[i+1]){
            d[++c1]=i;
            ans[i]=a[i];
        }
    }for(int i=1;i<cnt;i++){
        b[++num]={a[c[i]],c[i],c[i+1]};
    }for(int i=1;i<c1;i++){
        b[++num]={a[d[i]],d[i+1],d[i]};
    }sort(b+1,b+1+num,[](Pl a,Pl b){return a.x>b.x;});
    //cout<<"visited="<<endl;
    //for(int i=0;i<n;i++)cout<<vis[i]<<' ';
    //cout<<endl;
    for(int i=1,j=n-1;i<=num;i++){
        int x=b[i].x,l=b[i].l,r=b[i].r;
        for(int k=l+1;k<=r-1;k++){
            while(vis[j])j--;
            ans[k]=j;
            vis[j]=1;
        }
    }
    return ans;
}
