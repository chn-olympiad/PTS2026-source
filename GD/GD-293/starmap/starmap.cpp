#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
int C,T,z,mn,bz[505],f[505][505],F[505][505],a[2505][505];
std::vector<int>b(5005);
void init(int c,int t){
	C=c,T=t;
	return;
}
void dfs(int d,int x,int n,int I){
	if(!mn) return;
	if(d>x){
		if(mn>z){
			mn=z;
			for(int i=1;i<d;i++) a[I][i]=b[i];
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)
				F[i][j]=f[i][j];
		}
		return;
	}
	for(int i=1;i<=n;i++){
		if(bz[i]) continue;
		int u=z,g[505][505];
		for(int j=1;j<d;j++){
			z+=f[b[j]][i],g[b[j]][i]=f[b[j]][i];
			if(!f[b[j]][i]) f[b[j]][i]=f[i][b[j]]=1;
		}
		b[d]=i,bz[i]=1,dfs(d+1,x,n,I),bz[i]=0,z=u;
		for(int j=1;j<d;j++) f[b[j]][i]=f[i][b[j]]=g[b[j]][i];
	}
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	int ans=m,w=p;
	memset(f,0,sizeof f);
	for(int i=0;i<m;i++)
		f[u[i]][v[i]]=f[v[i]][u[i]]=1;
	if(k==2){
		report(n*(n-1)/2);
		std::vector<int>s(k);
		for(int i=1;i<n;i++)
			for(int j=i+1;j<=n;j++){
				if(f[i][j]) continue;
				s[0]=i,s[1]=j,invert(s);
			}
		return;
	}
	for(int i=1;i<=p;i++){
		mn=1e9,dfs(1,k,n,i);
		int t=k*(k-1)/2;
		if(t-mn>mn){
			ans+=t-mn-mn;
			for(int j=1;j<=n;j++) for(int l=1;l<=n;l++)
				f[j][l]=F[j][l];
		}
		else{w=std::min(w,i-1);break;}
	}
	report(ans);
	for(int i=1;i<=w;i++){
		std::vector<int>s(k);
		for(int j=0;j<k;j++) s[j]=a[i][j+1];
		invert(s);
	}
}
void report(int c);
void invert(std::vector<int> s);
/*
0 1
4 2 2 20
1 2
2 3
*/
/*
0 1
6 1 3 20
1 2
*/
