#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;
const double eps=1e-12;
int C;
int T;

void init(int c,int t){
	C=c;
	T=t;
	return;
}
int vis[100005];
bitset<505>b;
vector<int>r;

int tot;
bitset<505>G[505];

inline int check(int k){
	int res=0;
	for (int i=0;i<k;i++){
		for (int j=i+1;j<k;j++){
			if (G[r[i]][r[j]]==1){
				res--;
			}
			else{
				res++;
			}
		}
	}
	return res;
}


vector<vector<int> >res;
inline void change(int k){
	for (int i=0;i<k;i++){
		for (int j=i+1;j<k;j++){
			if (G[r[i]][r[j]]){
				G[r[i]][r[j]]=0;
				G[r[j]][r[i]]=0;
			}
			else{
				G[r[i]][r[j]]=1;
				G[r[j]][r[i]]=1;
			}
		}
	}
	res.push_back(r);
	return;
}


int ans;

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	ans=m;
	for (int i=0;i<m;i++){
		G[u[i]][v[i]]=1;
		G[v[i]][u[i]]=1;
	}
	int cnt=0;
	r.resize(k);
	long double ttt=4399.31513;
	srand(time(0));
	report(n*(n-1)/2); 
	while (ttt>eps && cnt<n*(n-1)/2){
		b&=0;
		r.clear();
		for (int i=1;i<=k;i++){
			int x=rand()%n+1;
			while (b[x]==1){
				x=(int)(rand()*ttt)%n+1;
				ttt*=0.977;	
			}
			b[x]=1;
			r.push_back(x);
		}
		cnt++;
		int de=check(k);
		if (de>0){
			change(k);
			ans+=de;
		}
		else if (rand()/de<ttt){
			change(k);
			ans-=de;
		}
		ttt*=0.937;
	} 
	for (int i=0;i<cnt;i++){
		vector<int>d=res[i];
		invert(d);
	} 
	return;
}

