#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;
int n,minn[30005],flg[30005],tot;
void init(int c, int t) {
    return;
}
int ask(int l,int r){
    //cout<<"ask "<<l<<" "<<r<<"\n";
    if(l==0&&r==n-1)return 0;
    if(l==0)return query(r+1,n-1);
    else return query(0,l-1);
}
struct node{int id,num;}a[30005];//place id must higher than num;
bool operator<(node x,node y){return x.num>y.num;}
std::vector<int> perm(int nn) {
    n=nn;
    /*
    query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    return std::vector<int>{4, 2, 5, 3, 0, 1};
    */
    //cout<<"at least running\n";
    memset(flg,0,sizeof flg);
    tot=0;
    vector<int>ans(n,0);
    int i;
    for(i=0;i<n;i++){
        int p=ask(0,i);
        minn[i]=p;
        if(p==0)break;
    }
    for(int j=n-1;j>=i+1;j--){
        int p=ask(j,n-1);
        minn[j]=p;
    }
    ans[0]=minn[0];
    ans[n-1]=minn[n-1];
    flg[ans[0]]=flg[ans[n-1]]=1;
    for(int j=1;j<=i;j++){
        if(minn[j]<minn[j-1])ans[j]=minn[j],flg[ans[j]]=1;
        else a[++tot]={j,minn[j]};
    }
    for(int j=n-2;j>i;j--){
        if(minn[j]<minn[j+1])ans[j]=minn[j],flg[ans[j]]=1;
        else a[++tot]={j,minn[j]};
    }
    sort(a+1,a+tot+1);
    int p=n-1;
    for(int i=1;i<=tot;i++){
        while(flg[p]==1)p--;
        //cout<<"goto "<<p<<","<<a[i].id<<"\n";
        ans[a[i].id]=p;
        flg[p]=1;
    }
    //for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    return ans;
}
//int main(){}
