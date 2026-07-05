#include "perm.h"
#include<cstdio>
#include<iostream>
#include<cstring>
#include<cmath>
using namespace std;
int k,g,a[30005],b[10][10];
bool vis[30005],flag;
void init(int c, int t) {
    k=c;
    return;
}
vector<int> v;
bool small_check(int l,int r){
    bool s[10]={0};
    for(int i=l;i<=r;i++)if(v[i]<10)s[v[i]]=1;
    for(int i=0;i<g;i++)if(!s[i])return i==b[l][r];
    return g==b[l][r];
}
bool check(){
    for(int i=0;i<g;i++)for(int j=i;j<g;j++)if(!small_check(i,j))return false;
    return true;
}
void dfs(int d){
    if(d>=g){
        if(check())flag=1;
        return;
    }
    for(int i=0;i<g;i++){
        if(vis[i])continue;
        vis[i]=1,v[i]=d;
        dfs(d+1);
        if(flag)return;
        vis[i]=0,v[i]=114514;
    }
    return;
}
vector<int> perm(int n) {
    memset(a,0,sizeof(a));
    memset(vis,0,sizeof(vis));
    g=n;v.clear();
    for(int i=0;i<n;i++)v.push_back(114514);
    if(k<=3){
        flag=0;
        int t;
        for(int i=0;i<n;i++)for(int j=i;j<n;j++)b[i][j]=query(i,j);
        for(int i=0;i<n;i++)if(b[i][i]){v[i]=0,vis[i]=1;break;}
        dfs(1);
    }
    else if(k==9||k==10){
        int tot=1,cnt;
        v[0]=0;a[0]=1;
        for(int i=1;i<n-1;i++)a[i]=query(0,i);a[n-1]=n;
        for(int i=1;i<n;i++){
            if(a[i]==a[i-1]){
                vis[i]=1;
                continue;
            }
            v[i]=a[i-1],cnt=a[i-1]+1;
            for(int j=tot;j<i;j++){
                if(cnt<a[i]){
                    if(vis[j])tot=j+1,v[j]=cnt++;
                }else break;
            }
        }
    }
    else{
        int l=0,r=n-1,mid,t=0,l_,r_;
        while(l<=r){
            mid=(l+r)/2;
            if(query(0,mid)>0)r=mid-1;
            else l=mid+1;
        }
        v[l]=0,r=l,vis[0]=1;
        while(1){
            mid=t+1;
            if(l==r)t=1;
            else t=query(l,r);
            for(int i=l;i<=r;i++){
                if(mid<t){if(v[i]==114514)v[i]=mid,vis[mid++]=1;}
                else break;
            }
//            cout<<l<<" "<<r<<"\n";
            if(l>0&&query(0,r)>t){
                l_=l;
                for(int i=int(log2(l));i>=0;i--)if(l_-(1<<i)>0&&query(l_-(1<<i),r)<t+1)l_-=(1<<i);
                l=l_-1,v[l]=t,vis[t]=1;
            }
            else{
                r_=r;
                for(int i=int(log2(n-1-r));i>=0;i--)if(r_+(1<<i)<n-1&&query(l,r_+(1<<i))<t+1)r_+=(1<<i);
                r=r_+1,v[r]=t,vis[t]=1;
            }
            if(l==0&&r==n-1)break;
        }
        for(int i=0,j=0;i<n;i++){
            if(v[i]==114514){
                while(vis[j])j++;
                v[i]=j++;
            }
        }
    }
//    for(int i=0;i<n;i++)cout<<v[i]<<" ";
//    cout<<"\n";
    return v;
}
