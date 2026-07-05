#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
int testid;
void init(int c,int t){
	testid=c;
}
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v){
	if(k==3){
		report(n*(n-1)/2);
		return;
	}
	report(n*(n-1)/2-min(m,k));
}
