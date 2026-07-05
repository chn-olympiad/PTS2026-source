#include "perm.h"
#include <bits/stdc++.h>
#define N 60005
using namespace std;

void init(int c, int t) {
    return;
}
int p[N],vis[N];
int qq(int l,int r){
    if(l>r)return -1;
    return query(l,r);
}
int hou[N],qian[N];
std::vector<int> perm(int n) {
    qian[n-1]=n;
    hou[0]=n;
    int wei=0;
    for(int i=n-2;i>=0;--i){
        qian[i]=qq(0,i);
        if(qian[i]==0){
            wei=i+1;break;
        }
    }
    for(int i=1;i<=wei;++i){
        hou[i]=qq(i,n-1);
    }
    memset(vis,0,sizeof(vis));
    memset(p,-1,sizeof(p));
    // cerr<<wei<<"oo\n";
    int l=wei,r=wei;
    p[wei]=0;
    int mu=1;
    stack<int> dui;
    while(1){
        if(l==0&&r==n-1)break;
        // cerr<<l<<' '<<r<<' '<<mu<<"::\n";
        if(hou[l]!=mu){
            while(1){
                ++r;
                if(qian[r]!=mu){
                    int zhi=min(hou[l],qian[r]);
                    p[r]=mu;
                    for(int j=mu+1;j<zhi;++j){
                        p[dui.top()]=j;
                        dui.pop();
                    }
                    mu=zhi;
                    if(qian[r]>=hou[l])break;
                }
                else{
                    dui.push(r);
                }
            }
        }
        else{
            while(1){
                --l;
                if(hou[l]!=mu){
                    int zhi=min(hou[l],qian[r]);
                    p[l]=mu;
                    for(int j=mu+1;j<zhi;++j){
                        p[dui.top()]=j;
                        dui.pop();
                    }
                    mu=zhi;
                    if(hou[l]>=qian[r])break;
                }
                else{
                    dui.push(l);
                }
            }
        }
    }
    for(int i=0;i<n;++i){
        if(p[i]==-1){
            // cerr<<"gg\n";
            continue;
        }
        vis[p[i]]=1;
    }
    vector<int> kong;
    for(int i=0;i<n;++i){
        if(!vis[i])kong.push_back(i);
    }
    vector<int> ans;
    for(int i=0;i<n;++i){
        if(p[i]!=-1)ans.push_back(p[i]);
        else{
            ans.push_back(kong.back());
            kong.pop_back();
        }
    }
    // for(int i=0;i<n;++i){
    //     cerr<<ans[i]<<" ";
    // }
    // cerr<<'\n';
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
80 79 50 5 6 12 13 14 15 16 17 18 19 20 21 9 99 98 97 96 95 94 93 92 91 90 89 88 87 86 85 84 83 82 81 78 77 76 75 74 73 72 71 70 69 68 67 63 62 61 60 59 58 57 56 55 54 53 52 51 49 48 47 46 45 44 43 42 41 40 39 38 37 36 35 34 33 32 31 30 29 28 27 26 25 24 23 22 4 3 2 1 11 10 9 8 7 66 65 64
*/