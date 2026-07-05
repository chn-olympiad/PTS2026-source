#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
using vi=vector<int>;
const int N=507;
int n,k,f[N][N],a[N],m;
vector<vi> vec;
void dfs(int x){
	if (x==n+1){
		if (m<k) return ;
		int ct=0,all=k*(k-1)/2;
		for (int i=1;i<=m;++i)
			for (int j=1;j<i;++j)
				ct+=f[a[i]][a[j]];
		if (ct*2>=all) return ;
		vi vc;vc.clear();
		for (int i=1;i<=m;++i)
			vc.push_back(a[i]);
		for (int i=1;i<=m;++i)
			for (int j=1;j<i;++j)
				f[a[i]][a[j]]^=1,f[a[j]][a[i]]^=1;
		vec.push_back(vc);
		return ;
	}
	dfs(x+1);
	if (m<k) a[++m]=x,dfs(x+1),--m;
}
void init(int c,int t){
}
void add(int a,int b,int c,int d){
	vi vc;vc.clear();
	for (int i=1;i<=n;++i)
		if (i!=a && i!=b && i!=c && i!=d){
			vc.push_back(i);
			if ((int)vc.size()==k-2) break;
		}
	f[a][b]^=1,f[b][a]^=1;
	f[b][c]^=1,f[c][b]^=1;
	f[c][d]^=1,f[d][c]^=1;
	f[d][a]^=1,f[a][d]^=1;
	vc.push_back(a),vc.push_back(b),vec.push_back(vc),vc.pop_back(),vc.pop_back();
	vc.push_back(b),vc.push_back(c),vec.push_back(vc),vc.pop_back(),vc.pop_back();
	vc.push_back(c),vc.push_back(d),vec.push_back(vc),vc.pop_back(),vc.pop_back();
	vc.push_back(d),vc.push_back(a),vec.push_back(vc),vc.pop_back(),vc.pop_back();
}
void starmap(int nn,int m,int kk,int p,vi u,vi v){
	memset(f,0,sizeof f),vec.clear(),n=nn,k=kk;
	for (int i=0;i<m;++i)
		f[u[i]][v[i]]=f[v[i]][u[i]]=1;
	if (k==2){
		report(n*(n-1)/2);
		for (int i=1;i<=n;++i)
			for (int j=1;j<i;++j)
				if (!f[i][j]) invert({i,j});
		return ;
	}
	dfs(1);
	for (int a=1;a<=n;++a)
		for (int b=1;b<=n;++b)
			for (int c=1;c<=n;++c)
				for (int d=1;d<=n;++d)
					if (a!=b && a!=c && a!=d && b!=c && b!=d && c!=d){
						int ct=f[a][b]+f[b][c]+f[c][d]+f[d][a];
						if (ct<2) add(a,b,c,d);
					}
	int ans=0;
	for (int i=1;i<=n;++i)
		for (int j=1;j<i;++j)
			ans+=f[i][j];
	report(ans);
	// for (auto i:vec)
	// 	invert(i);
}