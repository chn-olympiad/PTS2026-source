#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N=3e4+5;
int query(int l, int r);
int cid,p[205],flag=0,vis[205],ttt[205][205],l,tt[205];
void init(int c, int t) {
    cid=c;
}
il void dfs(int now) {
    if(flag)return;
    if(now==l-1) {
        for(int i=0;i<l;i++) {
            for(int j=0;j<l;j++)tt[j]=0;
            for(int j=i,k=0;j<l;j++) {
                tt[p[j]]=1;
                while(tt[k])k++;
                if(ttt[i][j]!=k&&j!=i)return;
            }
        }
        flag=1;
        return;
    }
    int st=0;
    for(int i=st;i<l;i++) {
        if(vis[i])continue;
        p[now]=i;vis[i]=1;
        dfs(now+1);vis[i]=0;
        if(flag)return;
    }
}
il void solve1() {
    flag=0;
    dfs(1);
}
std::vector<int> perm(int n) {l=n;
    if(n<=100) {
        for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)ttt[i][j]=query(i,j);
        p[0]=ttt[1][n-1],p[n-1]=ttt[0][n-2];
        vis[p[0]]=vis[p[n-1]]=1;
        solve1();vector<int>ans;
        for(int i=0;i<n;i++)ans.push_back(p[i]);
        return ans;
    } else {
        vector<int>ans;
        for(int i=0;i<n;i++)ans.push_back(i);
        return ans;
    }
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/