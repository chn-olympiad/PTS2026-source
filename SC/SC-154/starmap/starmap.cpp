#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=502;
int C,T,ans,tot;
bool e[N][N];
vector<int> a[N*N];
void init(int c,int t){
	C=c,T=t;
	return;
}
void starmap(int n,int m,int kk,int pp,vector<int> u,vector<int> v){
	tot=0;
	memset(e,0,sizeof e);
	for(int i=0;i<m;i++){
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	bool op=1;
	ans=m;
	if(kk==2){
		report(min(n*(n-1)/2,m+pp));
		return;
	}else if(kk==3){
		while(op){
			op=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						if(e[i][j]+e[j][k]+e[i][k]<=1){
							op=1;
							ans+=(3-(e[i][j]+e[j][k]+e[i][k])*2);
//							cout<<i<<" "<<j<<" "<<k<<" "<<(3-(e[i][j]+e[j][k]+e[i][k])*2)<<endl;
							tot++;
							a[tot].emplace_back(i);
							a[tot].emplace_back(j);
							a[tot].emplace_back(k);
							e[i][j]^=1; e[j][i]^=1;
							e[i][k]^=1; e[k][i]^=1;
							e[k][j]^=1; e[j][k]^=1;
						}
		}
	}else if(kk==4){
		while(op){
			op=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int p=k+1;p<=n;p++)
							if(e[i][j]+e[j][k]+e[i][k]+e[i][p]+e[j][p]+e[k][p]<=2){
								op=1;
								ans+=(6-(e[i][j]+e[j][k]+e[i][k]+e[i][p]+e[j][p]+e[k][p])*2);
//							cout<<i<<" "<<j<<" "<<k<<" "<<(3-(e[i][j]+e[j][k]+e[i][k])*2)<<endl;
								tot++;
								a[tot].emplace_back(i); a[tot].emplace_back(j);
								a[tot].emplace_back(k); a[tot].emplace_back(p);
								e[i][j]^=1; e[j][i]^=1; e[i][p]^=1; e[p][i]^=1; e[i][k]^=1; e[k][i]^=1;
								e[p][j]^=1; e[j][p]^=1; e[k][j]^=1; e[j][k]^=1;
								e[k][p]^=1; e[p][k]^=1;
							}
		}
	}else if(kk==5){
		while(op){
			op=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int p=k+1;p<=n;p++)
							for(int q=p+1;q<=n;q++)
								if(e[i][j]+e[i][k]+e[i][p]+e[i][q]+e[j][k]+e[j][p]+e[j][q]+e[k][p]+e[k][q]+e[p][q]<=4){
									op=1;
									ans+=(10-(e[i][j]+e[i][k]+e[i][p]+e[i][q]+e[j][k]+e[j][p]+e[j][q]+e[k][p]+e[k][q]+e[p][q])*2);
//							cout<<i<<" "<<j<<" "<<k<<" "<<(3-(e[i][j]+e[j][k]+e[i][k])*2)<<endl;
									tot++;
									a[tot].emplace_back(i); a[tot].emplace_back(j);
									a[tot].emplace_back(k); a[tot].emplace_back(p); a[tot].emplace_back(q);
									e[i][j]^=1; e[j][i]^=1; e[i][p]^=1; e[p][i]^=1; e[i][k]^=1; e[k][i]^=1; e[i][q]^=1; e[q][i]^=1;
									e[p][j]^=1; e[j][p]^=1; e[k][j]^=1; e[j][k]^=1; e[j][q]^=1; e[q][j]^=1;
									e[k][p]^=1; e[p][k]^=1; e[q][k]^=1; e[k][q]^=1;
									e[p][q]^=1; e[q][p]^=1;
								}
		}
	}else if(kk==6){
		while(op){
			op=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int p=k+1;p<=n;p++)
							for(int q=p+1;q<=n;q++)
								for(int l=q+1;l<=n;l++)
									if(e[i][j]+e[i][k]+e[i][p]+e[i][q]+e[i][l]+e[j][k]+e[j][p]+e[j][q]+e[j][l]+e[k][p]+e[k][q]+e[k][l]+e[p][q]+e[p][l]+e[q][l]<=7){
										op=1;
										ans+=(15-(e[i][j]+e[i][k]+e[i][p]+e[i][q]+e[i][l]+e[j][k]+e[j][p]+e[j][q]+e[j][l]+e[k][p]+e[k][q]+e[k][l]+e[p][q]+e[p][l]+e[q][l])*2);
//							cout<<i<<" "<<j<<" "<<k<<" "<<(3-(e[i][j]+e[j][k]+e[i][k])*2)<<endl;
										tot++;
										a[tot].emplace_back(i); a[tot].emplace_back(j);
										a[tot].emplace_back(k); a[tot].emplace_back(p); a[tot].emplace_back(q); a[tot].emplace_back(l);
										e[i][j]^=1; e[j][i]^=1; e[i][p]^=1; e[p][i]^=1; e[i][k]^=1; e[k][i]^=1; e[i][q]^=1; e[q][i]^=1; e[i][l]^=1; e[l][i]^=1;
										e[p][j]^=1; e[j][p]^=1; e[k][j]^=1; e[j][k]^=1; e[j][q]^=1; e[q][j]^=1; e[j][l]^=1; e[l][j]^=1;
										e[k][p]^=1; e[p][k]^=1; e[q][k]^=1; e[k][q]^=1; e[k][l]^=1; e[l][k]^=1;
										e[p][q]^=1; e[q][p]^=1; e[p][l]^=1; e[l][p]^=1;
										e[l][q]^=1; e[q][l]^=1;
									}
		}
	}
	report(ans);
//	cout<<tot<<" "<<pp<<endl;
//	return;
	if(tot>pp) return;
	for(int i=1;i<=tot;i++) invert(a[i]),a[i].clear();
}