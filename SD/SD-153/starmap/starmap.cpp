#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
int C;
void init(int c,int t){
	C=c;
	return;
}
int cnt=0;
int g[510][510];
vector<int>tmp[250010];
int p[510][510];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			g[i][j]=0;
		}
	}
	for(int j=0;j<u.size();j++){
		g[u[j]][v[j]]=1;
		g[v[j]][u[j]]=1;
	}
	if(k==3){
		int sz=0;
		for(int i=2;i<n;i++){
			for(int j=1;j<i;j++){
				if(!g[i][j]){
					sz++,tmp[sz].clear();
					tmp[sz].push_back(j),tmp[sz].push_back(i),tmp[sz].push_back(i+1);
					g[i][j]^=1,g[i+1][j]^=1,g[i][i+1]^=1;
					g[j][i]^=1,g[j][i+1]^=1,g[i+1][i]^=1;
				}
			}
		}
		int c=0,ls=0;
		for(int i=1;i<n;i++){
			if(!g[i][n]){
				if(!c)ls=i;
				c++;
			}
			if(c==2){
				sz++;
				tmp[sz].clear(); 
				tmp[sz].push_back(ls);
				tmp[sz].push_back(i);
				tmp[sz].push_back(n);
				g[ls][i]^=1,g[i][n]^=1,g[ls][n]^=1;
				g[i][ls]^=1,g[n][i]^=1,g[n][ls]^=1;
				c=0;
			}
		}
		int cnt=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<i;j++){
				cnt+=g[i][j];
			}
		}
		report(cnt);
		for(int i=1;i<=sz;i++){
			invert(tmp[i]);
		}
		return;
	}
	int sz=1;
	for(int i=1;i<=n;i++){
		int c=0;
		for(int j=1;j<=n;j++){
			if(i==j)continue;
			if(g[i][j]==0)c++,tmp[sz].push_back(j);
			if(c==k-1){
				tmp[sz].push_back(i);
				for(int j:tmp[sz]){
					for(int k:tmp[sz]){
						g[j][k]^=1;
					}
				}
				sz++;
				c=0;
			}
		}
		tmp[sz].clear();
	}
	int ans=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<i;j++){
			if(g[i][j])ans++; 
		}
	}
	report(ans);
	for(int i=1;i<sz;i++){
		invert(tmp[i]);
	}
	return;
}
//cd desktop/day2/starmap
//g++ grader.cpp starmap.cpp -o starmap -std=c++14 -O2 -static
//starmap.exe
