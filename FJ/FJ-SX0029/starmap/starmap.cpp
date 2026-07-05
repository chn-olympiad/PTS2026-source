#include<bits/stdc++.h>
#include "starmap.h"
const int N=510;
using namespace std;
void init(int c,int t){
	return ;
}
int a[N][N];
struct aaa{int i,j,k;};
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	int ans=0;
	vector<vector<int> >kkk;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)a[i][j]=1;
	for(int i=0;i<m;i++)
		a[u[i]][v[i]]=a[v[i]][u[i]]=-1,ans++;
	queue<aaa > q;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				int num=a[i][j]+a[j][k]+a[i][k];
				if(num==3)q.push((aaa){i,j,k});
			}
		}
	}
	int now=0;
	while(!q.empty()&&now<p){
		aaa w=q.front();
		q.pop();
		if(a[w.i][w.j]+a[w.j][w.k]+a[w.i][w.k]!=3)continue;
		a[w.i][w.j]=a[w.j][w.k]=a[w.i][w.k]=-1;
		a[w.j][w.i]=a[w.k][w.j]=a[w.k][w.i]=-1;
		ans+=3,now++;
		kkk.push_back(std::vector<int>{w.i,w.j,w.k});
	}
	if(now==p){
		report(ans);
		for(auto v:kkk)
			invert(v);
		return ;
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				int num=a[i][j]+a[j][k]+a[i][k];
				if(num==1)q.push((aaa){i,j,k});
			}
		}
	}
	while(!q.empty()&&now<p){
		aaa w=q.front();
		q.pop();
		if(a[w.i][w.j]+a[w.j][w.k]+a[w.i][w.k]!=1)continue;
		a[w.i][w.j]*=-1;
		a[w.j][w.k]*=-1;
		a[w.i][w.k]*=-1;
		a[w.j][w.i]*=-1;
		a[w.k][w.j]*=-1;
		a[w.k][w.i]*=-1;
		ans+=1,now++;
		kkk.push_back(std::vector<int>{w.i,w.j,w.k});
		if(now==p)break;
		if(a[w.i][w.k]==1)swap(w.k,w.j);
		if(a[w.j][w.k]==1)swap(w.i,w.k);
		if(a[w.i][w.j]==1){
			for(int k=1;k<=n;k++){
				if(k==w.i||k==w.j)continue;
				if(a[w.i][k]+a[k][w.j]==2){
					a[w.i][w.j]=a[w.j][k]=a[w.i][k]=-1;
					a[w.j][w.i]=a[k][w.j]=a[k][w.i]=-1;
					now++,ans+=3;
					kkk.push_back(std::vector<int>{w.i,w.j,k});
					break;
				}
			}
		}
		for(int k=1;k<=n;k++){
			if(k==w.i||k==w.j)continue;
			int num=a[w.i][w.j]+a[w.j][k]+a[w.i][k];
			if(num==1)q.push((aaa){w.i,w.j,k});
		}
		for(int k=1;k<=n;k++){
			if(k==w.k||k==w.j)continue;
			int num=a[w.j][w.k]+a[w.j][k]+a[w.k][k];
			if(num==1)q.push((aaa){w.k,w.j,k});
		}
		for(int k=1;k<=n;k++){
			if(k==w.i||k==w.k)continue;
			int num=a[w.i][w.k]+a[w.i][k]+a[w.k][k];
			if(num==1)q.push((aaa){w.k,w.i,k});
		}
	}
	report(ans);
	
	for(auto v:kkk)
		invert(v);
	return ;
}