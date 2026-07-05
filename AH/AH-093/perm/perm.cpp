#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	std::vector<int> a;
	int g[105][105];
	for(int i=0;i<n;i++)
		a.push_back(i);
	for(int i=0;i<n;i++)
		for(int j=i;j<n;j++)
			g[i][j]=query(i,j);
	do{
		bool f=1;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				bool t[105]={0};
				for(int l=i;l<=j;l++) t[a[l]]=1;
				for(int l=0;l<=n;l++){
					if(!t[l]){
						if(l!=g[i][j])
							f=0;
						break;
					}
				}
				if(!f) break;
			}
			if(!f) break;
		}
		if(f) break;
	}while(next_permutation(a.begin(),a.end()));
	return a;
}
