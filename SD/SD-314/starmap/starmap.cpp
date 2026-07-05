#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define endl '\n'
#define pr(x) pair<x,x>
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=5e2+10;
void init(int c,int t)
{
	return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	report(m+min(p,(n*(n-1)/2-m)));	
	vector<int> ans;
	up(i,1,p,1){
		up(j,1,k,1){
			ans.push_back(j);
		}
		invert(ans);
	}
	return;
}
	
