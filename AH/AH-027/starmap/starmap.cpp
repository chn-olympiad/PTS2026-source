#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<cstdlib>
#include<vector>
#include "starmap.h"
using namespace std;
typedef long long ll;
const int maxn=50050;
vector<int> g[maxn];
bool vis[550][550];
int ans=0,n,m,k,p;
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	ans=0;
	for(int i=0;i<=n;i++){
		g[i].clear();
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			vis[i][j]=0;
		}
	}
	for(int i=0;i<u.size();i++){
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
		vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
		//cout<<u[i]<<' '<<v[i]<<endl;
		ans++;
	}
	int cnt=0;
	vector<int> a,b,c;a.clear(),b.clear(),c.clear();
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				int tot=0;
				tot=vis[i][j]+vis[j][k]+vis[i][k];
				if(tot<=1){
					ans+=3-tot-tot;
					vis[i][j]^=1,vis[j][i]^=1;
					vis[j][k]^=1,vis[k][j]^=1;
					vis[i][k]^=1,vis[k][i]^=1;
					a.push_back(i),b.push_back(j),c.push_back(k);
					cnt++;
				}
				if(cnt==p){
					break;
				}
			}
			if(cnt==p)break;
		}
		if(cnt==p)break;
	}
	//cout<<ans;
	report(ans);//cout<<"ok";
	if(k!=3)return;
	std::vector<int> vans;
	for(int i=0;i<a.size();i++){
		vans.clear();vans.push_back(a[i]);
		vans.push_back(b[i]);vans.push_back(c[i]);
		invert(vans);
	}
}
void init(int c,int t){
	
}
