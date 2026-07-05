#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
}
vector<int> ans;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	int x=(n*(n-1)/2-m)/(k*(k-1)/2)*(k*(k-1)/2)+m;
	report(x);
	invert(ans);
	return ;
}
