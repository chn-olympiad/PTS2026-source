#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int a[505];
vector<int> vec;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (int i=1;i<=n;i++)
    {
    	a[i]=0;
	}
    for (int i=0;i<m;i++)
    {
    	a[u[i]]=a[u[i]]+1;
    	a[v[i]]=a[v[i]]+1;
	}
	int ans=0;
	for (int i=1;i<=n;i++)
	{
		ans=ans+(n-1)-(n-1-a[i])%(k-1);
	}
    report(ans/2);
}
