#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
    return;
}
int cl[30005],cr[30005];
std::vector<int>perm(int n){
    vector<int>a;
    int lst=n;
    for(int i=0;i<=n;i++)cl[i]=0,cr[i]=n-1;
    for(int i=0;i<n;i++)a.push_back(-1);
    int pos=0;
    for(int r=n-2;r>=0;r--){//query 0~r
        int x=query(0,r);
        if(x!=lst){
            for(int i=x+1;i<lst;i++)cr[i]=r;
            a[r+1]=x,cr[x]=-1;
        }
        lst=x;pos=r+1;
        if(x==0)break;
    }
    if(lst){
        for(int i=1;i<lst;i++)cr[i]=pos;
        a[0]=0,cr[0]=-1,pos=0;
    }
    int lss=n;
    for(int l=1;l<=pos;l++){
        int x=query(l,n-1);
        if(x!=lss){
            for(int i=x+1;i<lss;i++)cl[i]=l;
            a[l-1]=x;cr[x]=-1;
        }
        lss=x;
    }
    if(lss){
        for(int i=1;i<lss;i++)cl[i]=pos;
    }
    int nl=pos,nr=pos;
    for(int i=0;i<n;i++){
        while(nl>=0&&a[nl]!=-1)nl--;
        while(nr<n&&a[nr]!=-1)nr++;
        if(cr[i]==-1)continue;
        if(nr==n||(nl>=0&&cl[i]<=nl)){
            a[nl]=i;
            //assert(cl[i]<=nl&&nl<=cr[i]);
        }
        else{
            a[nr]=i;
            //assert(cl[i]<=nr&&nr<=cr[i]);
        }
    }
    return a;
}
