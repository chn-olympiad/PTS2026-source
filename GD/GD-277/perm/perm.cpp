#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int x=0;
	std::vector<int> ans(n,n);
    for(int i=0;i<n;i++)
	{
		int y=query(0,i),z=i;
		while(y>x)
		{
			ans[z]=x;
			x++; z--;
		}
	}
    return ans;
}
