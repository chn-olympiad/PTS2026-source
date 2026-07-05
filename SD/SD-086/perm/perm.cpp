#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int l = 0,r = n-1;
	bool flag = 0;
	int q1[n+8],ne[n+8],ans[n+8];
	for(int i = 0;i <= n-1;i++)q1[i] = qn[i] = -1;
	if((q1[0] = query(0,0)) >= 1)
	{
		ans[0] = 0,ne[0] = 1;
		int r = 0;
		for(int i = 1;i <= n-1;i++)q1[i] = query(0,i);
		for(int i = 1;i < n;i++)if(q1[i] != q1[i-1])ans[i] = q1[i-1],ne[q1[i-1]] = q1[i];
	}
	std::vector<int>q;
	for(int i = 0;i <= n-1;i++)q.push_back(ans[i]);
    return q;
}
