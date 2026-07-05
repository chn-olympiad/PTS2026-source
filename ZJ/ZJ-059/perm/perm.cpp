#include<bits/stdc++.h>
#include"perm.h"
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=3e4+10;
int ans[N],b[N],a[N];
vector<int>as;
void init(int c,int t){}
vector<int>perm(int n){
    as.clear();
    int iq=n-1,mi=n,ip=0;
    fr(i,2,n){
        int x=query(i-1,n-1);
        a[i-1]=x;
        if(x<mi){
            b[x]=1,mi=ans[i-1]=x;
            if(!x){ip=i-1; break;}
        }
    }
    mi=n;
    gr(i,n-1,ip){
        int x=query(0,i-1); a[i+1]=x;
        if(x<mi) b[x]=1,mi=ans[i+1]=x;
    }
    int ix=1,iy=n;
    while(a[ix]||a[iy]){
        while(b[iq]) iq--;
        if(a[ix]>a[iy]){
            if(!ans[ix])
                ans[ix]=iq,b[iq]=1;
            ix++;
        }
        else{
            if(!ans[iy])
                ans[iy]=iq,b[iq]=1;
            iy--;
        }
    }
    fr(i,1,n) as.push_back(ans[i]);
    fr(i,0,n) b[i]=ans[i]=a[i]=0;
    return as;
}