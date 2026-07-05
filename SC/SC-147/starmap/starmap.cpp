#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

const int N=3e5+10;
int cnt[N];
 
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	for(int i=1;i<=n;i++) cnt[i]=0;
    for(int i=0;i<m;i++) 
    {
    	cnt[u[i]]++,cnt[v[i]]++; 
	}
	long long res=n*(n-1)/2,ct=0;
		for(int i=1;i<=n;i++) 
	{
		if((n-cnt[i]-1)%2==1&&(k-1)%2==0) ct++;
	}
    report(res-(ct+1)/2);
}