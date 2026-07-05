#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int C,T;
inline void init(const int c,const int t){C=c,T=t;return;}
inline void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	if(k*(k-1)/2%2==0&&m%2==0&&n*(n-1)/2%2==1)report(n*(n-1)/2-1);
	else report(n*(n-1)/2);
	return;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
