#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--)
void init(int c,int t){
    return;
}
const int N=3e4+10;
int a[N],b[N],vis[N];
vector<int> perm(int n){
    int now=n-1;
    fo(i,0,n-1)vis[i]=0,b[i]=-1;
    while(now!=0){
        int x=query(0,now-1);
        a[now]=x;
        if(x==0)break;
        now--;
    }
    int idx=now;
    now--;
    while(now!=-1){
        int x=query(now+1,n-1);
        a[now]=x;
        now--;
    }
    re(i,n-1,idx){
        if(i==n-1||a[i]!=a[i+1])b[i]=a[i],vis[a[i]]=1;
    }
    fo(i,0,idx-1){
        if(i==0||a[i]!=a[i-1])b[i]=a[i],vis[a[i]]=1;
    }
    int l=0,r=n-1,p=n-1;
    while(r>=l){
        while(vis[p])p--;
        while(b[l]!=-1)l++;
        while(b[r]!=-1)r--;
        if(r<l)break;
        if(a[l]>a[r]){
            b[l]=p;
        }else{
            b[r]=p;
        }
        vis[p]=1;
    }
    vector<int> ans;
    fo(i,0,n-1)ans.push_back(b[i]);
    return ans;
}