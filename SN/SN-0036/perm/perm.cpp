#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	query(1,1);
	srand(time(0));
	std::vector<int>ans;
	bool b[101];
    for(int i=1;i<=n;i++)
    {
    	int t=rand()%101;
    	while(b[t])t=rand()%101;
    	ans.push_back(t);
	}
	return ans;
}
