#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t){}
void starmap(int n, int m, int k, int p, std::vector<int> u,vector<int> v)
{
	if((k*(k-1)/2)&1)report(n*(n-1)/2);
	else if((m&1)==((n*(n-1)/2)&1))report(n*(n-1)/2);
	else report(n*(n-1)/2-1);
}
