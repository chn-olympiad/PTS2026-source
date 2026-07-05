#include "starmap.h"
#include <bits/stdc++.h>
#include <vector>
using namespace std;
void init(int c, int t) {
    return;
}
int book[505];
vector< vector<int> > zh;
vector<int> book1;
int num=0;
void dfs(int idx,int cnt,int k,int n){
    if(idx>=n+1){
        vector<int> v;
        if(cnt==k){
            num++;
            book1.push_back(0);
            for(int i=1;i<=n;i++){
                if(book[i]) v.push_back(i);
            }
            zh.push_back(v);
        }
        return;
    }
    dfs(idx+1,cnt,k,n);
    book[idx]=1;
    dfs(idx+1,cnt+1,k,n);
    book[idx]=0;
    return;
}
vector<int> ans_v;
int ans=-1;
int mp[505][505];
void dfs1(int idx,int k,int n,int np,int p){
    if(idx>=num || p>=np){
        int cnt=0;
        //cout<<"\n";
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
               // cout<<mp[i][j]<<" ";
                if(mp[i][j]==1) cnt++;
            }
            //cout<<"\n";
        }
        if(cnt>ans){
            ans=cnt;
            ans_v.clear();
            for(int i=0;i<num;i++){
                ans_v.push_back(book1[i]);
                //cout<<" "<<ans_v[i];
                //cout<<"\n";
            }
            
        }
        return;
    }
    
    dfs1(idx+1,k,n,np,p);
    book1[idx]=1;
    for(int i=0;i<k;i++){
        for(int j=i+1;j<k;j++){
            mp[zh[idx][i]][zh[idx][j]]=!mp[zh[idx][i]][zh[idx][j]];
        }
    }
    dfs1(idx+1,k,n,np,p+1);
    book1[idx]=0;
    for(int i=0;i<k;i++){
        for(int j=i+1;j<k;j++){
            mp[zh[idx][i]][zh[idx][j]]=!mp[zh[idx][i]][zh[idx][j]];
        }
    }
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    memset(mp,0,sizeof mp);
    memset(book,0,sizeof book);
    ans_v.clear();
    zh.clear();
    book1.clear();
    for(int i=0;i<m;i++){
        mp[u[i]][v[i]]=1;
    }
    dfs(1,0,k,n);
    // cout<<"\n";
    // for(int i=0;i<num;i++){
    //     for(int j=0;j<k;j++){
    //         cout<<zh[i][j]<<" ";
    //     }
    //     cout<<"\n";
    // }
    // cout<<"\n";
    dfs1(0,k,n,p,0);
    report(ans);
    //cout<<"\n";
    for(int i=0;i<num;i++){
        //cout<<ans_v[i]<<" ";
        if(ans_v[i]){
            // for(auto a:zh[i]){
            //     cout<<a<<" ";
            // }
            // cout<<"\n";
            invert(zh[i]);
        }
    }
    return;
}
