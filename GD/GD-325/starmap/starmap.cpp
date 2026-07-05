#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){ return ; }
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(k==2){
		map<pair<int,int>,int> mp;
		report(n*(n-1)/2);
		for(int i=1;i<=m;i++)mp[make_pair(u[i-1],v[i-1])]++;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(mp[make_pair(i,j)]==0){
					invert(vector<int>{i,j});
				}
			}
		}
	}
	else{
		report(n*(n-1)/2);
	}
}

