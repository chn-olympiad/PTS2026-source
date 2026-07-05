#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t){
    return;
}
int catch_query(int l,int r){
    // cerr<<l<<" "<<r<<"\n";
    return query(l,r);
}
#define query(l,r) catch_query(l,r)
vector<int>perm(int n){
    set<int>spare;
    vector<int>result(n,0);
    vector<bool>vis(n,false);
    int l,r;
    l=0;
    r=n-1;
    result[0]=query(1,n-1);
    result[n-1]=query(0,n-2);
    vis[result[0]]=true;
    vis[result[n-1]]=true;
    int maxn=n-1;
    while(l+1<r){
        if(result[l]>result[r]){
            while(maxn>result[l]){
                if(!vis[maxn]){
                    spare.insert(maxn);
                }
                maxn--;
            }
            l++;
            int tmp=query(l+1,r);
            if(tmp==maxn){
                result[l]=*spare.begin();
                spare.erase(result[l]);
                vis[result[l]]=true;
            }else{
                result[l]=tmp;
                vis[result[l]]=true;
            }
        }else{
            while(maxn>result[r]){
                if(!vis[maxn]){
                    spare.insert(maxn);
                }
                maxn--;
            }
            r--;
            int tmp=query(l,r-1);
            if(tmp==maxn){
                result[r]=*spare.begin();
                spare.erase(result[r]);
                vis[result[r]]=true;
            }else{
                result[r]=tmp;
                vis[result[r]]=true;
            }
        }
    }
    // for(int x:result)cerr<<x<<" ";
    // cerr<<"\n";
    return result;
}
