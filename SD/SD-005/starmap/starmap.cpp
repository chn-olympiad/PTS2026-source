#include"starmap.h"
#include<iostream>
#include<random>
#include<vector>
using namespace std;
int b[510][510],t1bf[20][20],fwc[20],t1ddz,t1dz;
vector<int> fw;
vector<vector<int>> d;
vector<int> t1d,t1dd,t1ds;
mt19937 rnd(268);
void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==3){
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				b[i][j]=0;
		for(int i=0;i<m;i++)
			b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		d.clear();
		for(int i=1;i<=n;i++){
			for(int j=1,lj=0;j<=n;j++){
				if(b[i][j] || i==j)
					continue;
				if(!lj){
					lj=j;
					continue;
				}
				d.push_back({i,j,lj});
				b[i][j]^=1;
				b[j][i]^=1;
				b[i][lj]^=1;
				b[lj][i]^=1;
				b[j][lj]^=1;
				b[lj][j]^=1;
				lj=0;
			}
		}
		if(b[n-2][n-1]+b[n-2][n]+b[n-1][n]<=1){
			d.push_back({n-2,n-1,n});
			b[n-2][n-1]^=1;
			b[n-1][n-2]^=1;
			b[n-2][n]^=1;
			b[n][n-2]^=1;
			b[n-1][n]^=1;
			b[n][n-1]^=1;
		}
		int d0=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				d0+=b[i][j];
		report(d0);
		for(auto i:d)
			invert(i);
	}
	else{
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				b[i][j]=0;
		for(int i=0;i<m;i++)
			b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		fw.clear();
		for(int i=0;i<(1<<n);i++){
			fwc[i]=fwc[i/2]+(i&1);
			if(fwc[i]==k)
				fw.push_back(i);
		}
		t1d.clear();
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				t1dz+=b[i][j];
		for(int _=1;_<=100;_++){
			for(int i=1;i<=n;i++)
				for(int j=1;j<=n;j++)
					t1bf[i][j]=b[i][j];
			t1dd.clear();
			for(int i=1;i<=p;i++){
				int j=fw[rnd()%fw.size()];
				t1ddz=0;
				t1dd.push_back(j);
				for(int j1=1;j1<=n;j1++)
					for(int j2=j1+1;j2<=n;j2++){
						if((j>>(j1-1)&1) && (j>>(j2-1)&1))
							t1bf[j1][j2]^=1;
						t1ddz+=t1bf[j1][j2];
					}
				if(t1ddz>t1dz){
					t1dz=t1ddz;
					t1d=t1dd;
				}
			}
		}
		report(t1dz);
		for(auto i:t1d){
			t1ds.clear();
			for(int j=0;j<n;j++)
				if(i>>j&1)
					t1ds.push_back(j+1);
			invert(t1ds);
		}
	}
	return;
}
