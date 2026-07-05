#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int q[105][105],book[105],num[N],zero,sum,idx,p[N],vis[N],tot;
//int ceshi[105][105]={{0,0,1,2,4,6},{0,0,1,2,4,5},{0,0,1,2,3,3},{0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0}};
bool flag;
vector<int>res;
int mp[105];
void init(int c,int t){
    idx=c;
    return;
}
bool check(int n){
    for(int i=1;i<=n;i++){
        for(int i=0;i<=n;i++)mp[i]=0;
        sum=0;
        for(int j=i;j<=n;j++){
            mp[num[j]]++;
            while(mp[sum]!=0)sum++;
            if(sum!=q[i][j])return 0;
        }
    }
    return 1;
}
void dfs(int summ,int n){
    if(flag)return;
    if(summ>n){
        if(check(n)){
            for(int i=1;i<summ;i++)res.push_back(num[i]);
            flag=1;
        }
        return;
    }
    if(summ==zero){
        dfs(summ+1,n);
        return;
    }
    for(int i=1;i<=n;i++){
        if(!book[i]){
            book[i]=1;
            num[summ]=i;
            dfs(summ+1,n);
            book[i]=0;
            num[summ]=0;
        }
    }
}
vector<int> solve2(int n){
    vector<int>tmp;
    for(int i=0;i<=n;i++)tmp.push_back(0);
    int l=1,r=n,zid=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(query(l-1,mid-1)>0){
            zid=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    l=zid,r=zid;
    int len=1;
    while(len<n){
        int me;
        if(l==1){
            me=query(l-1,r);
            if(me==len){
                tmp[--l]=len;
            }
            else{
                tmp[++r]=len;
            }
        }
        else{
            me=query(l-2,r-1);
            if(me==len){
                tmp[++r]=len;
            }
            else{
                tmp[--l]=len;
            }
        }
        len++;
    }
    vector<int>ans;
    for(int i=1;i<=n;i++)ans.push_back(tmp[i]);
    return ans;
}
vector<int> perm(int n){
    if(idx==9||idx==10){
        vector<int>ans;
        for(int i=0;i<n;i++)ans.push_back(0);
        memset(p,0,sizeof(p));
        memset(vis,0,sizeof(p));
        for(int i=n-1;i>=1;i--){
            p[i]=query(0,i-1);
            if(p[i]!=p[i+1]);
                ans[i]=p[i],vis[p[i]]=1;
        }
        tot=0;
        for(int i=0;i<n;i++){
            if(ans[i]==0){
                while(!vis[tot])tot++;
                ans[i]=tot;
                vis[tot]=1;
            }
        }
        return ans;
    }
    if(idx==11||idx==12){
        return solve2(n);
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=i;j++){
            q[j][i]=query(j-1,i-1);
            if(i==j&&q[j][i]==1)num[i]=0,zero=i;
        }
    }
    flag=0;
    res.clear();
    memset(book,0,sizeof(book));
    dfs(1,n);
    return res;
}
