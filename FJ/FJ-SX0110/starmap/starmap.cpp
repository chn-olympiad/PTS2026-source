#include<bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    std::vector<int> ans[p+5];
    int a[520][520]={0};
    int sum=m;
    for(int i=0;i<m;i++){
		a[u[i]][v[i]]=1;
		a[v[i]][u[i]]=1;
	}
    srand(time(nullptr));
    int sm=0;
    int b[1145]={0},vis[1145]={0};
    for(int i=1;i<=5000000/std::max(n,k*k)&&sm<p;i++){
		for(int j=1;j<=n;j++)vis[j]=0;
		for(int j=1;j<=k;j++){
			do{
				b[j]=rand()%n+1;
			}while(vis[b[j]]);
			vis[b[j]]=1;
		}
		int num=0;
		std::sort(b+1,b+k+1);
		for(int j=1;j<k;j++){
			for(int jj=j+1;jj<=k;jj++){
				if(a[b[j]][b[jj]]==1)num++;
			}
		}
		if(k*(k-1)/2-num>num){
			sm++;
			std::sort(b+1,b+k+1);
			for(int j=1;j<=k;j++)ans[sm].push_back(b[j]);
			sum+=k*(k-1)/2-2*num;
			for(int j=1;j<=k;j++){
				for(int jj=1;jj<=k;jj++){
					a[b[j]][b[jj]]^=1;
				}
			}
		}
	}
    report(sum);
    
    for(int i=1;i<=sm;i++){
		invert(ans[i]);
	}
    
    
    
    
  /*  
    
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
    */
}
