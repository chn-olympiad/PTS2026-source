#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N=505;

int cc;
int a[N][N],f[N];
set<pair<int,int>> q;
set<int> s[N];

void init(int c, int t){
	cc=c;
}

void ch(int x,int y){
	a[x][y]^=1,a[y][x]^=1;
	q.erase({f[x],x}),q.erase({f[y],y});
	if(a[x][y]){
		s[x].insert(y);
		s[y].insert(x);
		f[x]++,f[y]++;
	}
	else{
		s[x].erase(y);
		s[y].erase(x);
		f[x]--,f[y]--;
	}
	q.insert({f[x],x}),q.insert({f[y],y});
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	memset(a,0,sizeof(a));
	memset(f,0,sizeof(f));
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) a[i][j]=1;
	for(int i=0;i<m;i++) a[u[i]][v[i]]=a[v[i]][u[i]]=0;
	if(k==3){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++){
			f[i]+=a[i][j];
			if(a[i][j]) s[i].insert(j);
		}
		for(int i=1;i<=n;i++) q.insert({f[i],i});
		vector<vector<int>> ans;
		while(1){
			int u=(*(--q.end())).second;
			if(f[u]<=1) break;
			int x=(*s[u].begin()),y=(*(--s[u].end()));
			ch(u,x),ch(u,y),ch(x,y);
			ans.push_back({u,x,y});
//			cout<<u<<" "<<x<<" "<<y<<"\n";
//			for(int i=1;i<=n;i++){
//				for(int j=1;j<=n;j++) cout<<a[i][j];
//				cout<<"\n";
//			}
//			cout<<"hhhhhh\n";
		}
		int sum=0;
		for(int i=1;i<=n;i++) for(int j=1;j<i;j++) sum+=(!a[i][j]);
		report(sum);
		for(auto u:ans) invert(u);
		q.clear();
		for(int i=0;i<=n+2;i++) s[i].clear();
		return;
	}
}



