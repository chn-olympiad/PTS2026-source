#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
struct node{
   int pos,x;
   friend bool operator < (node a,node b){
       if(a.x!=b.x)return a.x>b.x;
       return a.pos<b.pos;
   }
}ns[100001];
void init(int c,int t){
    return ;
}
bool sealed[100001]={};
int tmp[100001]={};
int Q(int l,int r){return query(l-1,r-1);}
vector<int> perm(int n) {
    for(int i=1;i<=100000;i++){
        ns[i].pos=ns[i].x=0;
    }
    memset(sealed,0,sizeof(sealed));
    memset(tmp,0,sizeof(tmp));
    int tot=0,j=0;
    vector<int> a(n+1,-1),upper(n+1,-1);
    vector<int> b(n,-1);
    int lastans=n+1;
    int pos_of_0;
    for(int l=2;l<=n;l++){
        int ans=Q(l,n);
        if(ans<lastans){
            lastans=ans;
            sealed[ans]=1;
            a[l-1]=ans;
        }else{
            ns[++tot]=node{l-1,lastans};
        }
        if(ans==0){
            pos_of_0=l-1;
            break;
        }
    }
    lastans=n+1;
    for(int r=n-1;r>=pos_of_0;r--){
        int ans=Q(1,r);
        if(ans<lastans){
            lastans=ans;
            sealed[ans]=1;
            a[r+1]=ans;
        }else{
            ns[++tot]=node{r+1,lastans};
        }
    }
    for(int i=0;i<n;i++){
        if(!sealed[i])tmp[++j]=i;
    }
    sort(ns+1,ns+tot+1);
    for(int i=1;i<=tot;i++){
        a[ns[i].pos]=tmp[j--];
    }
    for(int i=1;i<=n;i++){
        b[i-1]=a[i];
    }
    return b;
}
