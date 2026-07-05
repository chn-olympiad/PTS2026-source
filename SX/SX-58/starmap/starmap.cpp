#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int n,m,c,t;
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v);
void report(int c);
int main()
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&m);
		report(m);
	}
	return 0;
}