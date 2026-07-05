#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

int A[505][505],D[25000005][10],tot;
vector<vector<int> >Ans;
void report(int c);
void invert(std::vector<int>s);
void init(int c,int t) {

}
inline bool check(int id,int k) {
	int now=0;
	for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++) now+=1-A[D[id][i]][D[id][j]]*2;
	if(now<=0) return 0;
	for(int i=1;i<=k;i++) for(int j=i+1;j<=k;j++) A[D[id][i]][D[id][j]]^=1,A[D[id][j]][D[id][i]]^=1;
	vector<int>t;
	for(int i=1;i<=k;i++) t.push_back(D[id][i]);
	Ans.push_back(t);
	return 1;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v) {
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) A[i][j]=0;
	for(int i=0;i<m;i++) A[u[i]][v[i]]=A[v[i]][u[i]]=1;
	tot=0,Ans.clear();
	if(k==3) for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) for(int k=j+1;k<=n;k++) D[++tot][1]=i,D[tot][2]=j,D[tot][3]=k;
	else for(int i=0;i<(1<<n);i++) if(__builtin_popcount(i)==k) {
		tot++;
		int id=0;
		for(int j=0;j<n;j++) if(i&(1<<j)) D[tot][++id]=j+1;
	}
	int flag=1;
	while(flag) {
		flag=0;
		for(int i=1;i<=tot;i++) flag|=check(i,k);
	}
	int ans=0;
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ans+=A[i][j];
	report(ans);
	if((int)Ans.size()<=p) for(auto i:Ans) invert(i);
}