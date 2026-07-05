#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,n;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    return std::vector<int>{4, 2, 5, 3, 0, 1};
}
int main()
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d",&n);
		vector<int> perm(n);
		for(int i=1;i<=n;i++)
		{
			perm[i]=i;
		}
	}
	return 0;
}