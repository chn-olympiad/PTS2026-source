#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
mt19937 wdz(time(0));
int zg,vis[510][510],st[510],tp,id[510],mx;
vector<vector<int> >ans,an;
vector<int>now;
void init(int c,int t){
	return;
}
void report(int c);
void invert(std::vector<int> s);
inline void solve(){
	for(int i=1;i<=tp;i++){
		now[i-1]=st[i];
		for(int j=i+1;j<=tp;j++){
			vis[min(st[i],st[j])][max(st[i],st[j])]^=1;
		}
	}
	tp=0;
	ans.push_back(now);
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				vis[i][j]=0;
			}
		}
		vector<int>().swap(now);
		now.push_back(0),now.push_back(0);
		for(int i=0;i<u.size();i++){
			vis[min(u[i],v[i])][max(u[i],v[i])]=1;
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!vis[i][j]){
					now[0]=i,now[1]=j;
					invert(now);
				}
			}
		}
		return;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			vis[i][j]=0;
		}
		id[i]=i;
	}
	mx=0;
	int ci=1e8/n/n/n;
	while(ci--){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				vis[i][j]=0;
			}
			id[i]=i;
		}
		shuffle(id+1,id+1+n,wdz);
		ans.clear();
		now.clear();
		for(int i=1;i<=k;i++){
			now.push_back(i);
		}
		for(int i=0;i<u.size();i++){
			vis[min(u[i],v[i])][max(u[i],v[i])]=1;
		}
		for(int i=1;i<=n;i++){
			tp=0;
			for(int j=i+1;j<=n;j++){
				if(!vis[min(id[i],id[j])][max(id[i],id[j])]){
					st[++tp]=id[j];
				}
				if(tp==k-1){
					st[++tp]=id[i];
					solve();
				}
			}
		}
		zg=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(vis[i][j]){
					zg++;
				}
			}
		}
		if(zg>mx){
			mx=zg;
			an=ans;
		}
	}
	report(mx);
	for(int i=0;i<min((int)an.size(),p);i++){
		invert(an[i]);
	}
	return;
}
