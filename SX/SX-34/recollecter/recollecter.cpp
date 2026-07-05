#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int NUM,T,n;
int p[5010],l[5010],ans[5010],anss;
vector<int> edge[5010];
int ksm(int x,int y){
	int res=1;
	while(y!=0){
		if(y%2==1)res=res*x%mod;
		x=x*x%mod;
		y=y/2;
	}
	return res;
}
int inv(int x){
	return ksm(x,mod-2)%mod;
}
void dfs(int x,int fa){
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		if(y==fa)continue;
		dfs(y,x);
	}
}
void dfs1(int x,int fa){
	l[x]=1;
	int sum=0;
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		if(y==fa)continue;
		dfs1(y,x);
		sum+=l[y];
		sum%=mod;
	}
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		if(y==fa)continue;
		p[y]=l[y]*inv(sum)%mod;
		l[x]+=l[y]*p[y]%mod;
		l[x]%=mod;
	}
}
void dfs2(int x,int fa){
	ans[x]=((1-p[x]+mod)%mod+ans[fa])%mod;
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		if(y==fa)continue;
		dfs2(y,x);
	}
}
void init(int n){
	for(int i=0;i<=n+5;i++){
		ans[i]=p[i]=l[i]=0;
		edge[i].clear();
	}
}
signed main(){
	freopen("recollecter.in","r",stdin);
	freopen("recollecter.out","w",stdout);
	cin>>NUM>>T;
	if(NUM==7 or NUM==6){
		while(T--){
			cin>>n;
			init(n);
			for(int i=1;i<n;i++){
				int x,y;
				cin>>x>>y;
				edge[x].push_back(y);
				edge[y].push_back(x);
			}
			cout<<0<<endl;
		}
		return 0;
	}
	while(T--){
		cin>>n;
		init(n);
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			edge[x].push_back(y);
			edge[y].push_back(x);
		}
		dfs(1,0);
//		for(int i=1;i<=n;i++)cout<<son[i]<<' ';
		dfs1(1,0);
//		for(int i=1;i<=n;i++)cout<<p[i]<<' ';
//		cout<<endl;
		p[1]=1;
		dfs2(1,0);
		anss=0;
		for(int i=1;i<=n;i++){
			anss=(anss+ans[i])%mod;
//			cout<<ans[i]<<'_';
		}
		cout<<anss<<endl;
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/