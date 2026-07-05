#include "starmap.h"
#include <vector>
int C,T,du[600];bool ed[600][600];
void init(int c,int t){
	C=c,T=t;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=0;i<=n;i++){
		du[i]=n-1;
		for(int j=0;j<=n;j++){
			ed[i][j]=0;
		}
	}
	int tot=(n)*(n-1)/2;
	for(int i=0;i<u.size();i++){
		int x=u[i],y=v[i];
		if(x>y){
			std::swap(x,y);
		}
		du[x]--;
		du[y]--;
		ed[x][y]=1;
	}
	std::vector<int> st(2);
	if(k==2){
		report(tot);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(ed[i][j]==0){
					st[0]=i;st[1]=j;
					invert(st);
				}
				
			}
		}
	}
	if(k==3){
		int len=u.size();
		int dt=tot-len;
		dt=(dt/3)*3;
		int sum=0;
		for(int i=1;i<=n;i++){
			sum+=du[i]%2;
		}
		sum/=2;
		report(tot-sum);
		std::vector<int> st(3);
		int ple=p;
		for(int i=1;i<=n;i++){
			int dot=0;
			int j=1;
			while(du[i]>=2 and j<=n){
//				std::cout<<j;
				if(ple==0){
					break;
				}
				if(j==i){
					j++;
					continue;
				}
				int x=i,y=j;
				if(x>y){
					std::swap(x,y);
				}
				if(ed[x][y]==0){
					if(dot==0){
						dot=j;
					}
					else{
						du[i]-=2;
						st[0]=i;
						st[1]=dot;
						st[2]=j;
						invert(st);
						ed[i][dot]=1;
						ed[i][j]=1;
						ed[dot][j]=!ed[dot][j];
						
						dot=0;
						ple--;
						
					}
				}
				j++;
			}
		}
		
	}
}
