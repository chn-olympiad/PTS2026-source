#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int Typ;
void init(int c,int t){Typ=c;}
const int maxn=500+5;
const double eps=1e-9;
const int V=1e9;
int G[maxn][maxn];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(Typ>=5&&Typ<=7){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) G[i][j]=0;
		for(int i=0;i<m;i++) G[u[i]][v[i]]=G[v[i]][u[i]]=1;
		vector<vector<int> > a;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				for(int k=1;k<=n;k++){
					if(k==i||k==j) continue;
					int cnt=G[i][j]+G[i][k]+G[j][k];
					if(cnt<=1){
						G[i][j]^=1,G[i][k]^=1,G[j][k]^=1;
						G[j][i]^=1,G[k][i]^=1,G[k][j]^=1;
						a.push_back({i,j,k});
					}
				}
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				ans+=G[i][j];
			}
		}
		report(ans);
		for(vector<int> &t:a) invert(t);
		return;
	}
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) G[i][j]=0;
	vector<int> t,vis;
	for(int msk=0;msk<(1<<n);msk++){
		if(__builtin_popcount(msk)==k) t.push_back(msk);
	}
	vis.resize(t.size());
	int cur=0,ans=0;
	vector<int> res=vis;
	for(int i=0;i<m;i++) G[u[i]][v[i]]=G[v[i]][u[i]]=1,cur++;
	ans=cur;
	int TT=1;
	while(TT--){
		double T=5000;
		while(T>eps){
			int x=rnd()%t.size(),msk=t[x];
			int k=cur;
			for(int i=0;i<n;i++){
				if(!(msk&(1<<i))) continue;
				for(int j=i+1;j<n;j++){
					if(!(msk&(1<<j))) continue;
					if(G[i+1][j+1]) k--;
					else k++;
				}
			}
			if(exp((k-cur)*T)>1.0*(rnd()%V)/V){
				for(int i=0;i<n;i++){
					if(!(msk&(1<<i))) continue;
					for(int j=i+1;j<n;j++){
						if(!(msk&(1<<j))) continue;
						if(G[i+1][j+1]) cur--,G[i+1][j+1]=G[j+1][i+1]=0;
						else cur++,G[i+1][j+1]=G[j+1][i+1]=1;
					}
				}
				vis[x]^=1;
			}
			int cnt1=0,cnt2=0;
			for(int i:vis) cnt1+=i;
			for(int i:res) cnt2+=i;
			if(cur>ans||(cur==ans&&cnt1<cnt2)){
				ans=cur;
				res=vis;
			}
			T*=0.997;
		}
	}
	report(ans);
	int len=t.size();
	for(int i=0;i<len&&p;i++){
		if(!res[i]) continue;
		p--;
		vector<int> tmp;
		for(int j=0;j<n;j++) if(t[i]&(1<<j)) tmp.push_back(j+1);
		invert(tmp);
	}
}