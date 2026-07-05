#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
int nxtl[30005],nxtr[30005],L[30005],R[30005];
void init(int c, int t){
    C=c;
}
std::vector<int> perm(int n){
    vector<int> v;
    for(int i=0;i<n;i++) v.push_back(0),L[i]=R[i]=-1;
    for(int i=0;i<=n;i++) nxtl[i]=i-1,nxtr[i]=i+1;
    int l=0; L[n-1]=n;
    for(int i=n-2;i>=0;i--){
        L[i]=query(0,i);
        if(!L[i]){l=i+1;break;}
    }int N;
    nxtl[l+1]=l-1; if(l)nxtr[l-1]=l+1;
    if(l){
        R[l]=query(l,n-1); R[0]=n;
        for(int j=l-1;j>=1;j--) R[j]=query(j,n-1);
    }
    int A=l-1,B=l+1;
    for(;A>=0||B<n;) if(R[A+1]<L[B-1]){
        int w=A;
        for(int i=R[A+1];i<min(R[A],L[B-1]);i++) v[w]=i,w=nxtr[w];
        nxtl[w]=A-1; if(A)nxtr[A-1]=w;A--;
    }else{
        int w=B;
        for(int i=L[B-1];i<min(R[A+1],L[B]);i++) v[w]=i,w=nxtl[w];
        if(w>=0)nxtr[w]=B+1; nxtl[B+1]=w; B++;
    }
    //for(auto p:v) printf("%d ",p);
   // printf("\n");
    return v;
}
