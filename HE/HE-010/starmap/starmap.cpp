#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int a[510][510],p[510];
mt19937 rnd('Áù');
void init(int c, int t){
	
}
void starmap(int n,int m,int K,int P,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=0;
	for(int i=0;i<m;i++) a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	int T=0,ans=m;
	vector<vector<int> > anss;
	if(K==3){
		while(P){
			int lstans=ans; 
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					for(int k=j+1;k<=n;k++){
						if(!P) break;
						int cnt=0;
						if(a[i][j]) cnt++;
						if(a[i][k]) cnt++;
						if(a[j][k]) cnt++;
						if(cnt>1) continue;
						a[i][j]^=1;
						a[i][k]^=1;
						a[j][k]^=1;
						ans+=3-2*cnt;
						vector<int> b;
						b.push_back(i); b.push_back(j); b.push_back(k);
						anss.push_back(b);
						P--;
					}
				}
			}
			if(ans==lstans) break;
		}
	}else{
		while(P && (++T)<=500000){
			for(int i=1;i<=n;i++) p[i]=i;
			shuffle(p+1,p+n+1,rnd);
			int sum=0;
			for(int i=1;i<=K;i++){
				int x=p[i];
				for(int j=i+1;j<=K;j++){
					int y=p[j];
					if(a[x][y]) sum--;
					else sum++;
				}
			}
			if(sum<=0) continue;
			P--;
			ans+=sum;
			vector<int> b;
			for(int i=1;i<=K;i++) b.push_back(p[i]);
			anss.push_back(b);
			for(int i=1;i<=K;i++){
				int x=p[i];
				for(int j=i+1;j<=K;j++){
					int y=p[j];
					a[x][y]^=1;
					a[y][x]^=1;
				}
			}
		}	
	}
	report(ans);
	for(int i=0;i<anss.size();i++) invert(anss[i]);
}

