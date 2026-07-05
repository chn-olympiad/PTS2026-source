#include<bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
	int n,m,k,p;
	std::vector<int>u,v;
	t--;
	while(t--){
		std::cin>>n>>m>>k>>p;
		for(int i=0;i<m;i++){
			int uu,vv;
			std::cin>>uu>>vv;
			u.push_back(uu);
			v.push_back(vv);
		}
	}
    return;
}
int father[1005][505];
const int N = 130005;
void inTree(int root,int n){
	for(int i=1;i<=n;i++)father[root][i] = i;
	return;
}
int find(int root,int u){
	if(father[root][u] == u)return u;
	father[root][u] = find(root,father[root][u]);
	return father[root][u];
}
void add(int root,int u,int v){
	u = find(root,father[root][u]);
	v = find(root,father[root][v]);
	if(u == v)return;
	father[root][u] = v;
	return;
}
bool issame(int root,int u,int v){
	u = find(root,father[root][u]);
	v = find(root,father[root][v]);
	if(u == v)return true;
	return false;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	std::vector<int> step[N];
	int numu = u.size();
	for(int i=1;i<=n;i++)inTree(i,n);
	for(int i=0;i<numu;i++){
		if(u[i] >= 1 && v[i] >= 1){
			add(u[i],u[i],v[i]);
			add(v[i],u[i],v[i]);
		}
	}
	int ans = m;
	int num = 0,cnt;
	while(p--){
		cnt = 0;
		bool stars[1005];
		for(int i=0;i<1005;i++)stars[i] = 0;
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				bool f = issame(i,i,j);
				if(f == 0){
					if(stars[i] == 0){
						step[num].push_back(i);
						stars[i] = 1;
						cnt++;
					}
					if(cnt == k)break;
					if(stars[j] == 0){
						step[num].push_back(j);
						stars[j] = 1;
						cnt++;
					}
					if(cnt == k)break;
				}
			}
			if(cnt == k)break;
		}
		if(cnt < k / 2)break;
		else if(cnt == k){
			int countt = 0;
			bool ff = 0;
			for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++){
					if(issame(step[num][i],step[num][i],step[num][j]) == 1){
						while(!step[num].empty())step[num].pop_back();
						ff = 1;
						break;
					}
				}
				if(ff == 1)break;
			}
			if(ff == 1)continue;
			for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++){
					if(issame(step[num][i],step[num][i],step[num][j]) == 0){
						add(step[num][i],step[num][i],step[num][j]);
						add(step[num][j],step[num][i],step[num][j]);
						countt++;
					}
				}
			}
			ans += countt;
			num++;
		}
	}
	report(ans);
	for(int i=0;i<num;i++){
		invert(step[i]);
	}
}
