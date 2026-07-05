#include "starmap.h"
#include<bits/stdc++.h>
int C,T;
void init(int c, int t) {
	C=c;
	T=t;
    return;
}
int g[600][600],jl[600][600],ans,TT;
std::vector<int> aa[12][600];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	TT++;
	ans=0;
	for(int i=0;i<m;i++){
		if(u[i]>v[i]){
			g[v[i]][u[i]]=1;
		}
		g[u[i]][v[i]]=1;
	}
    for(int i=1;i+k<=n;i++){
		int sum1=0,sum0=0,sum=0;
		for(int j=i+k;j<=n;j++){
			if(!g[i][j]){
				sum++;
				jl[i][j]=1;
			}else{
				jl[i][j]=0;
			}
		}
		
		if(sum%2==1){
			for(int j=i;j<=i+k-2;j++){
				for(int kk=j+1;kk<=i+k-2;kk++){
					g[j][kk]=!g[j][kk];
				}
			}
		}
		for(int j=i+1;j<=i+k-1;j++){
			if(g[i][j]){
				sum1++;
			}else{
				sum0++;
			}
		}
		if(sum1>=sum0){
			ans+=sum0;
			jl[i][i+k-1]=0;
		}else{
			for(int j=i;j<=i+k-1;j++){
				for(int kk=j+1;kk<=i+k-1;kk++){
					g[j][kk]=!g[j][kk];
				}
			}
			ans+=sum1;
			jl[i][i+k-1]=1;
		}
		for(int j=i+1;j<=i+k-2;j++){
			for(int kk=i+k-1;kk<=n;kk++){
				if(jl[i][kk]){
					g[j][kk]=!g[j][kk];
				}
			}
		}
		//std::cout<<sum1<<" "<<sum0<<std::endl;
	}
	int sum1=0,sum0=0;
	for(int j=n-k+1;j+1<=n;j++){
		for(int kk=j+1;kk<=n;kk++){
			if(g[j][kk]==1){
				sum1++;
			}else{
				sum0++;
			}
		}
	}
	if(sum1>=sum0){
		ans+=sum0;
		jl[n-k+1][n]=0;
	}else{
		ans+=sum1;
		jl[n-k+1][n]=1;
	}
	report(n*(n-1)/2-ans);
	for(int i=1;i<=n-k+1;i++){
		for(int kk=1;kk<=k-1;kk++){
			aa[TT][i].push_back(i+kk-1);
		}
		for(int j=i+k-1;j<=n;j++){
			if(jl[i][j]){
				aa[TT][i].push_back(j);
				for(int kk=0;kk<k;kk++){
					//std::cout<<aa[TT][i][kk]<<" ";
				}
				//std::cout<<std::endl;
				invert(aa[TT][i]);
				aa[TT][i].pop_back();
			}
		}
	}
}
