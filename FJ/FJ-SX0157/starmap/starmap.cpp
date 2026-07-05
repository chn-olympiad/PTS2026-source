#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int g[505][505];
void init(int c, int t) {
    return;
}
vector<vector<int> >ans;
vector<int>res;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	if(k==3){
		ans.clear(),res.clear();
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) g[i][j]=0;
		for(int i=0;i<m;i++){
			int x=u[i],y=v[i];
			if(x>y) swap(x,y);
			g[x][y]=1;
		}
		for(int i=1;i<n;i++)
			for(int j=i+1;j<n;j++){
				if(!g[i][j]){
					res.clear();
					g[i][j]=1;
					g[i][n]^=1,g[j][n]^=1;
					res.push_back(i),res.push_back(j),res.push_back(n);
					ans.push_back(res);
				}
			}
		int lst=-1;
		for(int i=1;i<n;i++){
			if(!g[i][n]){
				if(lst!=-1){
					g[i][n]=g[lst][n]=1;
					g[lst][i]^=1;
					res.clear();
					res.push_back(lst),res.push_back(i),res.push_back(n);
					ans.push_back(res);
					lst=-1;
				}
				else lst=i;
			}
		}
		int sum=0;
		for(int i=1;i<n;i++)
			for(int j=i+1;j<=n;j++)
				if(g[i][j]) sum++;
		report(sum);
		for(int i=0;i<ans.size();i++) invert(ans[i]);
		return;
	}
	else{
		report(n*(n-1)/2);
	}
}
//48+30+12+100+12+0=202
