#include "perm.h"
#include <cstring>
#define re register

namespace Case1 {
	int a[30004];
	inline std::vector<int> solve(const int n)
	{
		memset(a,0,sizeof a);
		int cnt=0;
		for(re int i=1,last=1;i!=n;++i)
		{
			int q=query(0,i)-1;
			if(q>cnt)
			{
				a[i]=++cnt;
				while(cnt!=q)
				{
					while(a[last]) ++last;
					a[last]=++cnt;
				}
			}
		}
		std::vector<int> ans;
		for(re int i=0;i!=n;++i)
			ans.emplace_back(a[i]);
		return ans;
	}
}
namespace Case2 {
	int a[30004];
	inline std::vector<int> solve(const int n)
	{
		memset(a,-1,sizeof a);
		int l,r,cnt=1;
		for(re int i=0;i!=n;++i) if(query(i,i)==1) {l=r=i; break;}
		a[l]=0;
		while(l || r+1!=n)
		{
			int q=query(0,r);
			if(q>cnt)
				for(re int i=l-1;~i;--i)
				{
					int q=query(i,r);
					if(q>cnt)
					{
						a[l=i]=cnt;
						while(++cnt!=q)
						{
							while(~a[++i]);
							a[i]=cnt;
						}
						break;
					}
				}
			else
				for(re int i=r+1;i!=n;++i)
				{
					int q=query(l,i);
					if(q>cnt)
					{
						a[r=i]=cnt;
						while(++cnt!=q)
						{
							while(~a[--i]);
							a[i]=cnt;
						}
						break;
					}
				}
		}
		std::vector<int> ans;
		for(re int i=0;i!=n;++i)
			ans.emplace_back(a[i]);
		return ans;
	}
}

int C,T;
void init(int c, int t) {
	if(c==9 || c==10) C=33;
    return;
}
std::vector<int> perm(int n) {
    if(C==33) return Case1::solve(n);
    return Case2::solve(n);
}
