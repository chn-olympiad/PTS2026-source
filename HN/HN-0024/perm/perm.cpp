#include<bits/stdc++.h>
#include "perm.h"
int o;
const int N = 3e4+10;
void init(int c,int t){
    o=c;
    return ;
}
std::vector<int> perm(int n){
    std::vector<int> ans;
    int a[N],vis[N];
    memset(a,-1,sizeof(a));
    memset(vis,0,sizeof(vis));
    if(o==9||o==10){
        a[0]=0;vis[0]=1;
        a[n-1]=query(0,n-2);vis[a[n-1]]=1;
        int last=1;
        for(int i=1;i<n-1;i++){
            int t=query(0,i);
            if(t!=last){
                a[i]=last;vis[last]=1;
            }
            last=t;
        }
        int cur=0;
        for(int i=0;i<n;i++){
            if(a[i]==-1){
                while(vis[cur]==1)cur++;
                a[i]=cur;vis[cur]=1;
            }
        }
        for(int i=0;i<n;i++)ans.push_back(a[i]);
        return ans;
    }
    if(o==11||o==12){
        int p;
        for(int i=1;i<n-1;i++){
            int t=query(i,n-1);
            if(t==0){
                p=i-1;break;
            }
            a[i-1]=t;
        }
        a[p]=0;
        for(int i=n-2;i>=p;i--){
            int t=query(0,i);
            a[i+1]=t;
        }
        for(int i=0;i<n;i++)ans.push_back(a[i]);
        return ans;
    }
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        int t=query(l,mid);
        if(t==0){
            l=mid+1;
        }else{
            r=mid;
        }
    }
    int pos=l,last=1;
    a[pos]=0,vis[0]=1;
    for(int i=pos+1;i<n;i++){
        int t=query(pos,i);
        if(t!=last){
            a[i]=last;vis[last]=1;
        }
        last=t;
    }
    if(vis[1]){
        for(int i=pos-1;i>=0;i--){
            int t=query(i,n-1);
            if(t!=last){
                a[i]=last;vis[last]=1;
            }
            last=t;
        }
    }else{
        for(int i=pos-1;i>=0;i--){
            int t=query(i,pos);
            if(t!=last){
                a[i]=last;vis[last]=1;
            }
            last=t;
        }
        for(int i=pos+1;i<n;i++){
            int t=query(0,i);
            if(t!=last){
                a[i]=last;vis[last]=1;
            }
            last=t;
        }
    }
    int cur=0;
    for(int i=0;i<n;i++){
        if(a[i]==-1){
            while(vis[cur]==1)cur++;
            a[i]=cur;vis[cur]=1;
        }
    }
    for(int i=0;i<n;i++)ans.push_back(a[i]);
    return ans;
}