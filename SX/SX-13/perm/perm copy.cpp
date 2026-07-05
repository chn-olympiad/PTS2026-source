#include "perm.h"

#include <bits/stdc++.h>

int C,T;
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
std::vector<int> perm(int n) {

    bool vis[60050];
    for(int i=0;i<=n;i++) vis[i]=false;
    std::priority_queue<std::pair<int,int> > q;
    while(!q.empty()) q.pop();
    std::vector<int> vec(n);

    int l=0,r=n-2;
    int last_res=query(0,n-2);
    vec[n-1]=last_res;
    vis[last_res]=true;
    while(1) {
        int res=query(0,r-1);
        // printf("query %d -> %d : %d last=%d\n",l,r-1,res,last_res);
        if(res<last_res) {
            vec[r]=res;
            vis[res]=true;
            if(res==0) {
                // printf("A\n");
                break;
            }
        }
        else { 
            // printf("B\n");
            q.push(std::make_pair(res+1,r));
            // break;
        }
        --r;
        last_res=res;
    }
    last_res=query(1,n-1);
    vec[0]=last_res;
    vis[last_res]=true;
    l=1;
    while(l<r) {
        int res=query(l+1,n-1);
        // printf("query %d -> %d : %d last=%d\n",l+1,n-1,res,last_res);
        if(res<last_res) {
            vec[l]=res;
            vis[res]=true;
        }
        else { 
            q.push(std::make_pair(res+1,l));
            // break;
        }
        ++l;
        last_res=res;
    }

    for(int i=n-1;i>=0;i--) {
        if(!vis[i]) {
            vec[q.top().second]=i;
            vis[i]=true;
            q.pop();
        }
    }

    // printf("\nRESULT:\n");
    // for(int i=0;i<n;i++) {
    //     printf("%d ",vec[i]);
    // }
    return vec;
}
