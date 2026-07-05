#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int c;
void init(int x, int t) {
    c=x;
    return;
}
bool disconn[501][501]={};
vector<vector<int> > op;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
    int ans=m;
    op.clear();
    if(c>=5&&c<=7){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                disconn[i][j]=1;
            }
        }
        for(int i=0;i<m;i++){
            disconn[u[i]][v[i]]=0;
            disconn[v[i]][u[i]]=0;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(j==i || disconn[i][j]==0)continue;
                for(int v=1;v<=n;v++){
                    if(v==i||v==j)continue;
                    if(disconn[i][v]==1&&disconn[i][j]==1){
                        disconn[i][j]=0;
                        disconn[i][v]=0;
                        disconn[j][i]=0;
                        disconn[v][i]=0;
                        if(disconn[v][j]==1){
                            ans+=3;
                            disconn[v][j]=disconn[j][v]=0;
                        }else{
                            ans++;
                            disconn[v][j]=disconn[j][v]=1;
                        }
                        vector<int> tmp;tmp.clear();
                        tmp.push_back(i);
                        tmp.push_back(j);
                        tmp.push_back(v);
                        op.push_back(tmp);
                    }
                }
            }
        }
        report(ans);
        for(int i=0;i<op.size();i++){
            invert(op[i]);
        }
    }
}
