#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4+10;
int a[N],b[N],f[N],k[N],cnt=0;
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    memset(f,0,sizeof f);
    cnt=0;
    std::vector<int> ans(n);
    a[1]=b[0]=n;
    int mid=0;
    for(int i=2;i<=n;i++){
        int p=n-i;
        int val=query(0,p);
        if(val==0){
            mid=p+1;
            break;
        }
        else a[i]=val;
    }
    ans[mid]=0;
    f[0]=1;
    for(int i=1;i<=mid;i++)
        b[i]=query(i,n-1);
    int l=mid,r=mid;
    while(l>0||r<n-1){
        if(a[n-r]<b[l]){
            int lv=a[n-r],lp=r;
            while(a[n-r]==lv) r++;
            ans[r]=lv;
            f[lv]=1;
            for(int i=lp+1;i<r;i++) k[++cnt]=i;
        }
        else{
            int lv=b[l],lp=l;
            while(b[l]==lv) l--;
            ans[l]=lv;
            f[lv]=1;
            for(int i=l+1;i<lp;i++) k[++cnt]=i;
        }
    }
    int v=0;
    for(int i=1;i<=cnt;i++){
        while(f[v]) v++;
        ans[k[i]]=v;
        f[v]=1;
    }
    return ans;
}
