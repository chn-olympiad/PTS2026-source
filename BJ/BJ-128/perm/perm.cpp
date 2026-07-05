#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,lim[15][15],lim2[30005],ans[30005],box[15];
bool tmp[15],vis[30005];
void init(int c, int t) {
    C=c;
    return;
}
void dfs(int cur,int n){
    if(cur>=n){
        bool flag=1;
        for(int i=0;i<n;i++){
            memset(tmp,0,sizeof(tmp));
            for(int j=n-1;j>=i;j--){
                tmp[box[j]]=1;
            }
            int mins;
            for(int j=0;j<=n;j++){
                if(!tmp[j]){
                    mins=j;
                    break;
                }
            }
            for(int j=n-1;j>=i;j--){
                if(mins!=lim[i][j]) flag=0;
                mins=min(mins,box[j]);
            }
        }
        if(flag){
            for(int i=0;i<n;i++) ans[i]=box[i];
        }
        return ;
    }
    for(int i=0;i<n;i++){
        if(!vis[i]){
            vis[i]=1;
            box[cur]=i;
            dfs(cur+1,n);
            vis[i]=0;
        }
    }
}
std::vector<int> perm(int n) {
    if(C<=3){
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                lim[i][j]=query(i,j);
            }
        }
        dfs(0,n);
        std::vector<int> res;
        res.clear();
        for(int i=0;i<n;i++) res.push_back(ans[i]);
        return res;
    }
    if(C==9||C==10){
        memset(ans,0,sizeof(ans));
        for(int i=0;i<n;i++){
            lim2[i]=query(0,i);
        }
        ans[0]=0;
        memset(vis,0,sizeof(vis));
        vis[0]=1;
        for(int i=1;i<n;i++){
            if(lim2[i]!=lim2[i-1]){
                ans[i]=lim2[i-1];
                vis[lim2[i-1]]=1;
            }
        }
        int loc=0;
        for(int i=1;i<n;i++){
            if(!ans[i]){
                while(vis[loc]){
                    loc++;
                }
                ans[i]=loc;
                vis[loc]=1;
            }
        }
        std::vector<int> res;
        res.clear();
        for(int i=0;i<n;i++) res.push_back(ans[i]);
        return res;
    }
    if(C==11||C==12){
        memset(vis,0,sizeof(vis));
        int maxs=-1;
        for(int i=0;i<n-1;i++){
            int tmp=query(i+1,n-1);
            if(i==0||tmp!=ans[i-1]){
                ans[i]=tmp;
                vis[tmp]=1;
                maxs=i;
            }
            else break;
        }
        for(int i=n-1;i>=0;i--){
            if(!vis[i]){
                ans[n-1]=i;
                break;
            }
        }
        for(int i=n-2;i>maxs;i--){
            int tmp=query(0,i-1);
            ans[i]=tmp;
        }
        std::vector<int> res;
        res.clear();
        for(int i=0;i<n;i++) res.push_back(ans[i]);
        return res;
    }
    return std::vector<int>{0};
}
