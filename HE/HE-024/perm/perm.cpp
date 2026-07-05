#include "perm.h"
#include<vector>
constexpr int N=3e4;
void init(int c,int t)
{
	return;
}
int lans[N+5],rans[N+5],st[N+5];
std::vector<int>perm(int n)
{
	int l=n-2,r=n,head=0;
	for(int i=1;i<n;i++)
	{
		lans[i]=query(i,n-1);
		if(lans[i]==0)
		{
			l=i-2;
			r=i;
			for(int j=n-2;j>l;j--)
				rans[j]=query(0,j);
			break;
		}
	}
	std::vector<int>re(n,0);
	lans[0]=rans[n-1]=n;
	for(int i=1;i<n;i++)
	{
		if(lans[l+1]>i&&rans[r-1]>i)
			re[st[head--]]=i;
		else if(lans[l+1]>i)
		{
			while(rans[r]==i)
			{
				st[++head]=r;
				r++;
			}
			re[r++]=i;
		}
		else
		{
			while(lans[l]==i)
			{
				st[++head]=l;
				l--;
			}
			re[l--]=i;
		}
	}
	return re;
}
