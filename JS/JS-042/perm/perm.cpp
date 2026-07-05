#include "perm.h"
#include<bits/stdc++.h>
int a[33333];
bool vis[33333];
void init(int c, int t) {
    return ;
}
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++){
        a[i]=-1;
    }
    memset(vis,0,sizeof(vis));
    int lst=n+1,to=n-1;
    std::vector<std::pair<int,int>> vec;
    for(int i=0;i<n-1;i++){
        int x=query(i+1,n-1);
        if(x==lst){
            vec.push_back(std::make_pair(x,i));
        }else{
            a[i]=x;
            vis[x]=1;
        }
        lst=x;
        if(x==0){
            to=i;
            break;
        }
    }
    if(to==n-1)a[n-1]=0,vis[0]=1;
    lst=n+1;
    for(int i=n-1;i>to;i--){
        int x=query(0,i-1);
        if(x==lst){
            vec.push_back(std::make_pair(x,i));
        }else{
            a[i]=x;
            vis[x]=1;
        }
        lst=x;
    }
    std::sort(vec.begin(),vec.end());
    std::reverse(vec.begin(),vec.end());
    int num=n-1;
    for(int i=0;i<(int)vec.size();i++){
        while(vis[num])num--;
        a[vec[i].second]=num;
        num--;
    }
    std::vector<int> out;
    for(int i=0;i<n;i++){
        out.push_back(a[i]);
    }
    return out;
}
