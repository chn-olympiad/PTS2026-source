#include"perm.h"
#include<algorithm>
#include<vector>
#include<cstdio>
using namespace std;
int id;
int n,m,k,z,x,p,y;
int ans[30005],tg[30005];
void init(int c,int t){
    id=c;
    return;
}
vector<int> perm(int n){
    //perm
    for(int i=0;i<=n;i++) tg[i]=1,ans[i]=0;
    x=query(1,n-1);
    y=query(0,n-2);
    ans[0]=x,ans[n-1]=y;
    tg[x]=0,tg[y]=0;
    int l=1,r=n-2;
    int t=n-1;
    for(int i=1;i<n-2;i++){
        if(x<y){
            p=query(l-1,r-1);
            if(p>=y){
                while(tg[t]==0) t--;
                ans[r]=t,tg[t]=0;
            }
            else{
                ans[r]=p,tg[p]=0,y=p;
            }
            r--;
        }
        else{
            p=query(l+1,r+1);
            if(p>=x){
                while(tg[t]==0) t--;
                ans[l]=t,tg[t]=0;
            }
            else{
                ans[l]=p,tg[p]=0,x=p;
            }
            l++;
        }
    }
    while(tg[t]==0) t--;
    ans[l]=t;
    vector<int> v;
    for(int i=0;i<n;i++) v.push_back(ans[i]);
    return v;
}
