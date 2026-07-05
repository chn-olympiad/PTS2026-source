#include<bits/stdc++.h>
#include "starmap.h"
namespace Solve_2{
	using namespace std;
	void solve(int n,int m){report(n*(n-1)/2);}
}
namespace Solve_3{
	using namespace std;
	int deg[505];
	void solve(int n,int m,vector<int> u,vector<int> v){
		int sum=0,ans=0;
		for(int i=1;i<=n;i++)	deg[i]=0;
		for(int i=0;i<m;i++){deg[u[i]]++;deg[v[i]]++;}
		for(int i=1;i<=n;i++)	sum+=(deg[i]&1);
		int k=(n-sum);ans=(sum/2)+(sum*(sum-2)/2);
		if(k%2==0){ans+=(k*(k-2)/2);ans+=k*sum;}
		if(k%2==1){ans+=(k*(k-1)/2);ans+=(k-1)*sum;}
		report(ans);
	}
}
namespace Solve_4{
	using namespace std;
	int pre[505],deg[505];
	void dfs(int x,int n,int k,int sum,int &ans){
		if(x==0){ans=max(ans,sum/2);return;}
		int now=0;
		for(int i=(x+1);i<=n;i++)	now+=((pre[i]>>(x-1))&1);
		for(int i=0;i<(1<<(x-1));i++){
			int val=(now+__builtin_popcount(i));
			if(val%(k-1)!=deg[x])	continue;
			pre[x]=i;dfs(x-1,n,k,sum+val,ans);
		}
	}
	void solve(int n,int m,int k,vector<int> u,vector<int> v){
		int ans=m;
		for(int i=1;i<=n;i++)	deg[i]=0;
		for(int i=0;i<m;i++){deg[u[i]]++;deg[v[i]]++;}
		for(int i=1;i<=n;i++)	deg[i]%=(k-1);
		dfs(n,n,k,0,ans);report(ans);
	}
}
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){Solve_2::solve(n,m);return;}
	if(k==3){Solve_3::solve(n,m,u,v);return;}
	if(n<=8){Solve_4::solve(n,m,k,u,v);return;}
}
