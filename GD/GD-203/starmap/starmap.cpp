#include<bits/stdc++.h>
//ext/pb_ds/priority_queue.hpp ::point_iterator
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {//点 边 每次选择 最多操作 初始边 
	vector<int>g[n+1];
	vector<vector<int>>tb(n+1,vector<int>(n+1,0));
	for(int i=0;i<m;i++){
		int uu=u[i],vv=v[i];
		g[uu].emplace_back(vv);
		g[vv].emplace_back(uu);
		tb[uu][vv]=1;
		tb[vv][uu]=1;
	}
    if(k>3&&k%2==0){
    	report(n*(n-1)/2);
    	return;
	}if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!tb[i][j]){
					invert(vector<int>{i,j});
				}
			}
		}
		return;
	}if(k==3||k%2==1){
		int odd=0;
		for(int i=1;i<=n;i++){
			odd+=(n-1-g[i].size())&1;
		}
		report(n*(n-1)/2-odd/2);
		if(k==3){
			for(int i=1;i<=n;i++){
				int p1=0,p2=0;
				for(int j=n;j>=1;j--)if(i!=j){
					if(!tb[i][j]){
						p2=p1,p1=j;
						if(p2){
							invert(vector<int>{i,p1,p2});
							tb[i][p1]^=1;tb[p1][i]^=1;tb[p1][p2]^=1;tb[p2][p1]^=1;tb[i][p2]^=1;tb[p2][i]^=1;
							p1=p2=0;
						}
					}
				}
			}
		}
	}
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -Wall -Wextra
//cd /d D:\GD-203\starmap
//10:09
//12:08 k=3 op=0
//456789         - 0-0   8   6 8   6 6   8 242   4 5 6 5       4 2 6   5 4   5 456         2323234     9     8 9 - =   - 0  -098     6 8 9 8   6 4  5645     4  5436   5 4  5343         432     4 5 6 8     8  764565   4 5 6 6   5 6  531343 432 456 8   8 8  764565   4 5 7 6 454   454   343 4 5 6 9   9 8  764565   4 5 6 6   5 3   1 454   4 5 6 5   4 2 456 5   5 6  545242
//12:34 k=3 op=1
/*
idk
*/
