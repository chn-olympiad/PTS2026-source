#include "starmap.h"
#include <bits/stdc++.h>
int C;
void init(int c, int t) {
	C=c;
    return;
}
int a[509][509];
int st1[1000009],st2[1000009],st3[1000009],tp=0;
void starmap(int n, int m, int k, int p,
			 std::vector<int> u,std::vector<int> v) {
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			a[i][j]=0;
		}
	}
	tp=0;
	for(int i=0;i<m;i++){
		a[u[i]][v[i]]=1;
		a[v[i]][u[i]]=1;
	}
	if(5<=C&&C<=7){
		int ans=0;
		for(int i=1;i<=n;i++){
			int ls=0;
			for(int j=1;j<=n;j++){
				if(j==i)continue;
				if(a[i][j]==0){
					if(ls){
						tp++;
						st1[tp]=i;
						st2[tp]=j;
						st3[tp]=ls;
						a[i][j]=1;
						a[j][i]=1;
						a[ls][i]=1;
						a[i][ls]=1;
						a[ls][j]^=1;
						a[j][ls]^=1;
						ls=0;
					}else{
						ls=j;
					}
				}
			}
		}
		//std::cout<<tp<<"\n";
		for(int i=1;i<=n;i++){
			for(int j=1;j<i;j++){
				ans+=a[i][j];
			}
		}
		report(ans);
		for(int i=1;i<=tp;i++){
			std::vector<int> o;
			o.push_back(st1[i]);
			o.push_back(st2[i]);
			o.push_back(st3[i]);
			invert(o);
		}
	}
}
