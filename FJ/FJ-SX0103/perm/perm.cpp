#include<bits/stdc++.h>
#include "perm.h"
#define MAXN 30005
#define MAXN0 25

using namespace std;

int C,T,N,vis[MAXN],mex[MAXN0][MAXN0],visNum[MAXN0],num[MAXN0],viss[MAXN0],flagAns;
vector<int> ans1;

void init(int c,int t)
{
    C=c,T=t;
    return ;
}

int getmex()
{
    for(int i=0;i<=N;i++) if(viss[i]==0) return i;
    return N;
}

void dfs(int p)
{
    if(flagAns) return ;
    if(p>=N){
        int flag=0;
        memset(viss,0,sizeof(viss));
        for(int i=0;i<N;i++){
            for(int j=i;j<N;j++){
                viss[num[j]]=1;
                if(getmex()!=mex[i][j]){
                    flag=1;
                    break;
                }
            }
            for(int j=i;j<N;j++) viss[num[j]]=0;
            if(flag) break;
        }
        if(!flag){
            flagAns=1;
            ans1=vector<int>(N,0);
            for(int i=0;i<N;i++) ans1[i]=num[i];
        }
        return ;
    }

    for(int i=0;i<N;i++){
        if(visNum[i]) continue;
        visNum[i]=1;
        num[p]=i;
        dfs(p+1);
        visNum[i]=0;
    }
    return ;
}

vector<int> perm(int n)
{
    N=n;
    vector<int> ans(n,0);

    if(C<=3){
        for(int i=0;i<n;i++) for(int j=i;j<n;j++) mex[i][j]=query(i,j);
        memset(visNum,0,sizeof(visNum));
        flagAns=0;
        dfs(0);
        return ans1;
    }

    if(C==9 || C==10){
        int lst=1,num;
        for(int i=0;i<=n;i++) vis[i]=0;
        for(int i=1;i<n;i++){
            num=query(0,i);
            if(num!=lst){
                ans[i]=lst;
                vis[lst]=1;
            }
            lst=num;
        }

        queue<int> q=queue<int>();
        for(int i=1;i<n;i++) if(!vis[i]) q.push(i);
        for(int i=1;i<n;i++){
            if(ans[i]) continue;
            ans[i]=q.front();
            q.pop();
        }

        return ans;
    }

    if(C==11 || C==12){
        int lst=0,num,p0=-1;
        for(int i=0;i<=n;i++) vis[i]=0;
        for(int i=0;i<n;i++){
            num=query(0,i);
            if(num && p0==-1) p0=i;
            if(num!=lst){
                ans[i]=lst;
                vis[lst]=1;
            }
            lst=num;
        }

        queue<int> q=queue<int>();
        for(int i=1;i<n;i++) if(!vis[i]) q.push(i);
        for(int i=p0-1;i>=0;i--){
            ans[i]=q.front();
            q.pop();
        }
        return ans;
    }

    return ans;
}