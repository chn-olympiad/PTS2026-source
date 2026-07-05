#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tag,c[511];
vector<int>edges[511];
bool t[511][511],ans[511][511],d[511][511];
void init(int c,int t){
	tag=c;
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	if(5<=tag&&tag<=7){
		for(int i=1;i<=n;i++){
			edges[i].clear();
			for(int j=1;j<=n;j++)ans[i][j]=t[i][j]=d[i][j]=0;
			c[i]=0;
		}
		for(int i=0;i<m;i++){
			edges[u[i]].push_back(v[i]);
			edges[v[i]].push_back(u[i]);
			t[u[i]][v[i]]=t[v[i]][u[i]]=1;
			d[u[i]][v[i]]=d[v[i]][u[i]]=1;
			if(v[i]==1)c[u[i]]^=1;
			if(u[i]==1)c[v[i]]^=1;
		}
		for(int i=2;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!t[i][j]){
					ans[i][j]^=1;ans[j][i]^=1;
					d[i][j]^=1;d[j][i]^=1;
					d[1][i]^=1;d[i][1]^=1;d[1][j]^=1;d[j][1]^=1;
					c[i]^=1;c[j]^=1;
				}
		for(int i=2;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!c[i]&&!c[j]){
					ans[i][j]^=1;ans[j][i]^=1;
					d[i][j]^=1;d[j][i]^=1;
					c[i]^=1;c[j]^=1;
					d[1][i]^=1;d[i][1]^=1;d[1][j]^=1;d[j][1]^=1;
				}
		int cnt=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				cnt+=d[i][j];
		report(cnt);
		for(int i=2;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(ans[i][j]){
					vector<int>v;
					v.push_back(1);v.push_back(i);v.push_back(j);
					invert(v);
				}
	}
}
