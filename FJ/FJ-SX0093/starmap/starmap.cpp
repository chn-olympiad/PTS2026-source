#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    report(n*(n-1)/2);
    if(k==2)
    {
		
		for(int i=0;i<m;i++)invert(std::vector<int>{u[i], v[i]});
		
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				invert(std::vector<int>{i, j});
			}
		}
	}
}
