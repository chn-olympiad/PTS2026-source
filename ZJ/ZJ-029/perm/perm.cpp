#include "perm.h"
#include<bits/stdc++.h>
#define N 1000050
using namespace std;
int query(int l,int r);
void init(int c,int t){
    return;
}
int vis[N];
int zuida=0;
int nowzhi=0;
int l=0,r=0;
vector<int>ans;
void get(int x){
    if(l==r){
        if(nowzhi==1){
            ans[x]=0;
            vis[0]=1;
        }
        else {
            while(vis[zuida]){
                zuida--;
            }
            ans[x]=zuida;
            vis[zuida]=1;
        }
    }
    else {
        if(x==l){
            int sum=query(l+1,r);
            if(sum==nowzhi){
                while(vis[zuida]){
                    zuida--;
                }
                ans[x]=zuida;
                vis[zuida]=1;
            }
            else {
                ans[x]=sum;
                vis[sum]=1;
            }
        }
        else {
            int sum=query(l,r-1);
            if(sum==nowzhi){
                while(vis[zuida]){
                    zuida--;
                }
                ans[x]=zuida;
                vis[zuida]=1;
            }
            else {
                ans[x]=sum;
                vis[sum]=1;
            }
        }
    }
    return;
}
vector<int> perm(int n){
    ans.clear();
    for(int i=0;i<n;i++)ans.push_back(-1);
    zuida=n-1;nowzhi=n;
    for(int i=0;i<=n-1;i++)vis[i]=0;
    l=0,r=n-1;
    while(l<=r){
        if(ans[l]==-1)get(l);
        if(ans[r]==-1)get(r);
        if(ans[l]>=ans[r]){
            nowzhi=min(nowzhi,ans[l]);
            l++;
        }
        else {
            nowzhi=min(nowzhi,ans[r]);
            r--;
        }
    }
    return ans;
}
