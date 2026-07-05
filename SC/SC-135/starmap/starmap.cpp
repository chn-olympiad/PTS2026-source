#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
const int N=505;
int a[N][N];
int b[N],K,P,nn;
vector<int> cho;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
void init(int c,int t){
	
}

int rev(vector<int> v){
	int sum=0;
	for(auto x: v)
		for(auto y: v){
			if(x>=y) continue;
			if(a[x][y]==1) sum--;
			else sum++;
		}
	return sum;
}

int ans=0;
int num=0;
vector<int> TRY;

void solve(){
	int sum=0;
	for(int i=1;i<=P && i*K<=nn;i++){
		sum+=rev(vector<int>(cho.begin()+(i-1)*K,cho.begin()+i*K));
		if(ans<sum) TRY=cho,num=i;
		ans=max(ans,sum);
		
	}
}
void dfs(int x,int n){
	if(x==n+1){
		solve();
		return;
	}
	for(int i=1;i<=n;i++){
		if(b[i]) continue;
		b[i]=1;
		cho.push_back(i);
		dfs(x+1,n);
		cho.pop_back();
		b[i]=0;
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	K=k,P=p,nn=n;
	memset(a,0,sizeof a);
	for(int i=0;i<m;i++){
		int x=u[i],y=v[i];
		a[x][y]=a[y][x]=1;
	}
	
	ans=0;

	dfs(1,n);
	
	report(ans+m);
	
	for(int i=1;i<=num;i++){
		invert(vector<int>(TRY.begin()+(i-1)*K,TRY.begin()+i*K));
//		for(auto x: vector<int>(TRY.begin()+(i-1)*K,TRY.begin()+i*K))
//			cout<<x<<' ';
//		cout<<'\n';
	}
	
//	cout<<TRY.size()<<'`';
}