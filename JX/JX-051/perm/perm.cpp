#include <bits/stdc++.h>
#include "perm.h"

void init(int c,int t){
    return;
}

std::vector<int> perm(int n){
    std::vector<int> a(n,-1);
    std::vector<bool> vis(n+1,false),flag(n+1,false);
    int pos=-1;
    for(int i(0);i<n-1;++i){
        a[i]=query(i+1,n-1);
        if(i>0&&a[i]==a[i-1]){
            continue;
        }
        flag[i]=true;
        vis[a[i]]=true;
        if(!a[i]){
            pos=i;
            break;
        }
    }
    if(!~pos){
        pos=n-1;
    }
    for(int i(n-1),j;i>pos;--i){
        a[i]=query(0,i-1);
        if(i<n-1&&a[i]==a[i+1]){
            continue;
        }
        flag[i]=true;
        vis[a[i]]=true;
    }
    std::vector<std::pair<int,int>> p;
    std::vector<int> q;
    for(int i(0);i<n;++i){
        if(!flag[i]){
            p.push_back(std::make_pair(a[i],i));
        }
        if(!vis[i]){
            q.push_back(i);
        }
    }
    std::sort(p.begin(),p.end(),std::greater<std::pair<int,int>>());
    for(auto t:p){
        int i=t.second;
        a[i]=q.back();
        q.pop_back();
    }
    return a;
}
