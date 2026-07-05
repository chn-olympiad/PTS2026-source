#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
int mp[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            mp[i][j]=0;
        }
    }
    for(int i=0;i<u.size();i++){
        mp[u[i]][v[i]]=1;
        mp[v[i]][u[i]]=1;
    }
    if(k==3){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(mp[i][j]==1) continue;
                for(int l=1;l<=n;l++){
                    if(mp[i][l]==1) continue;
                    if(i==j||j==l||l==i) continue;
                    mp[i][j]=1-mp[i][j];
                    mp[i][l]=1-mp[i][l];
                    mp[j][l]=1-mp[j][l];
                    mp[j][i]=1-mp[j][i];
                    mp[l][i]=1-mp[l][i];
                    mp[l][j]=1-mp[l][j];
                    // invert(vector<int>{i,j,l});
                    break;
                }
            }
        }
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(mp[i][j]) cnt++;
            }
        }
        report(cnt);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                mp[i][j]=0;
            }
        }
        for(int i=0;i<u.size();i++){
            mp[u[i]][v[i]]=1;
            mp[v[i]][u[i]]=1;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(mp[i][j]==1) continue;
                for(int l=1;l<=n;l++){
                    if(mp[i][l]==1) continue;
                    if(i==j||j==l||l==i) continue;
                    mp[i][j]=1-mp[i][j];
                    mp[i][l]=1-mp[i][l];
                    mp[j][l]=1-mp[j][l];
                    mp[j][i]=1-mp[j][i];
                    mp[l][i]=1-mp[l][i];
                    mp[l][j]=1-mp[l][j];
                    invert(vector<int>{i,j,l});
                    break;
                }
            }
        }
    }
    queue<int> q;
    int vis[505];
    if(k!=3){
        for(int i=1;i<=n;i++) vis[i]=0;
        q.push(1);
        while(q.size()){
            int u=q.front();
            q.pop();
            vis[u]=0;
            vector<int> ans;
            for(int i=1;i<=n;i++){
                if(u==i) continue;
                if(mp[u][i]==0){
                    ans.push_back(i);
                }
                if(ans.size()==k-1){
                    ans.push_back(u);
                    for(int j=0;j<ans.size();j++){
                        for(int l=0;l<ans.size();l++){
                            int jj=ans[j],ll=ans[l];
                            if(!vis[jj]&&jj!=u) q.push(jj),vis[jj]=1;
                            if(jj==ll) continue;
                            mp[jj][ll]^=1;
                        }
                    }
                    ans.clear();
                }
            }
            // if(ans.size()>k/2){
            //     for(int i=1;i<=n;i++){
            //         if(i==u) continue;
            //         if(mp[u][i]==0) continue;
            //         ans.push_back(i);
            //         if(ans.size()==k-1) break;
            //     }
            // }
            // if(ans.size()==k-1){
            //     ans.push_back(u);
                // cout<<u<<" "<<'\n';
            //     for(int j=0;j<ans.size();j++){
            //         for(int l=0;l<ans.size();l++){
            //             int jj=ans[j],ll=ans[l];
            //             if(!vis[jj]&&jj!=u) q.push(jj),vis[jj]=1;
            //             if(jj==ll) continue;
            //             mp[jj][ll]^=1;
            //         }
            //     }  
            // }
            ans.clear();  
        }
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(mp[i][j]) cnt++;
            }
        }
        report(cnt);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                mp[i][j]=0;
            }
        }
        for(int i=0;i<u.size();i++){
            mp[u[i]][v[i]]=1;
            mp[v[i]][u[i]]=1;
        }
        for(int i=1;i<=n;i++) vis[i]=0;
        q.push(1);
        while(q.size()){
            int u=q.front();
            q.pop();
            vis[u]=0;
            vector<int> ans;
            for(int i=1;i<=n;i++){
                if(u==i) continue;
                if(mp[u][i]==0){
                    ans.push_back(i);
                }
                if(ans.size()==k-1){
                    ans.push_back(u);
                    invert(ans);
                    for(int j=0;j<ans.size();j++){
                        for(int l=0;l<ans.size();l++){
                            int jj=ans[j],ll=ans[l];
                            if(!vis[jj]&&jj!=u) q.push(jj),vis[jj]=1;
                            if(jj==ll) continue;
                            mp[jj][ll]^=1;
                        }
                    }
                    ans.clear();
                }
            }
            // if(ans.size()>(k-2)/2+1){
            //     for(int i=1;i<=n;i++){
            //         if(i==u) continue;
            //         if(mp[u][i]==0) continue;
            //         ans.push_back(i);
            //         if(ans.size()==k-1) break;
            //     }
            // }
            // if(ans.size()==k-1){
            //     ans.push_back(u);
            //     invert(ans);
            //     for(int j=0;j<ans.size();j++){
            //         for(int l=0;l<ans.size();l++){
            //             int jj=ans[j],ll=ans[l];
            //             if(!vis[jj]&&jj!=u) q.push(jj),vis[jj]=1;
            //             if(jj==ll) continue;
            //             mp[jj][ll]^=1;
            //         }
            //     }  
            // }
            ans.clear();  
        }
    }
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
/0 1
4 2 2 20
1 2
2 3
*/