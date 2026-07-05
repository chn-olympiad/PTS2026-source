#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    if(m==2)
    {
    	report(n*(n-1)/2);
    	return;
	}
	if(m==1 || m==0)
	{
		report(p);
		return;
	}
}