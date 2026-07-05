#include "starmap.h"
#include <bits/stdc++.h>
void init(int c,int t){
    return;
}
const int N=500;
bool a[N][N];
std::vector<std::vector<int>> ans;
void starmap(int n,int m,int k,int p,std::vector<int> U,std::vector<int> V){
    if (k!=3){
        report(n*(n-1)/2);
        return;
    }
    ans.clear();
    memset(a,0,sizeof a);
    int cnt=m;
    for (int i=0;i<m;i++) a[U[i]][V[i]]=a[V[i]][U[i]]=1;
    for (int i=2;i<=n;i++){
        for (int j=i+1;j<=n;j++){
            if (!a[i][j]){
                ans.push_back(std::vector<int>{1,i,j});
                a[i][j]=a[j][i]=1;
                cnt++;
                if (a[1][i]) cnt--;
                else cnt++;
                if (a[1][j]) cnt--;
                else cnt++;
                a[1][i]=a[i][1]=1-a[1][i];
                a[1][j]=a[j][1]=1-a[1][j];
            }
        }
    }
    for (int i=2;i<=n;i++){
        for (int j=i+1;j<=n;j++){
            if (!a[1][i] and !a[1][j]){
                ans.push_back(std::vector<int>{1,i,j});
                if (a[i][j]) cnt--;
                else cnt++;
                cnt+=2;
                a[1][i]=a[i][1]=1-a[1][i];
                a[1][j]=a[j][1]=1-a[1][j];
                a[i][j]=a[j][i]=1-a[i][j];
            }
        }
    }
    report(cnt);
    for (auto i : ans){
        invert(i);
    }
    return;
}
