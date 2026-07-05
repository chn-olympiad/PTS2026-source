#include <bits/stdc++.h>

namespace solve
{
	void main(int _id)
	{
		int x,y;
		std::cin>>x>>y;
		std::cout<<x+y;
	}
}

int main()
{
#define _PROBLEM_T "string"
#if 1
	freopen(_PROBLEM_T".in","r",stdin);
	freopen(_PROBLEM_T".out","w",stdout);
#endif
	int c,T;
	std::cin>>c>>T;
	while(T--) solve::main(c);
	return 0;
}