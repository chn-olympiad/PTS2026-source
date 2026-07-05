#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) 
{
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n,-1);
	int r=-1, l=n;
	int Max=-1;
	for(int i=0;i<n;i++)
	{
		//std::cout << i << " ";
		if(i>Max)//i is not in [0,r]
		{
			//std::cout << "i is not in [0,r]";
			int mid;
			for(;;)
			{
				mid=(n+r)>>1;
				if(query(0,mid)!=i)
				{
					break; 
				}
				r=mid;
			}
			int L=r+1, R=mid;
			while(L<R)
			{
				int Mid=(L+R)>>1;
				if(query(0,Mid)==i)
				{
					L=Mid+1;
				}
				else
				{
					R=Mid;
				}
			}
			ans[L]=i;
			r=L;
			if(i==0) l=r;
			Max=query(0,r)-1;
		}
		else//i is in [0,r]
		{
			//std::cout << "i is in [0,r]";
			
			if(i!=1 && query(l,r)!=i)//i is in [l,r]
			{
				for(int j=l;j<=r;j++)
				{
					if(ans[j]==-1)
					{
						ans[j]=i;
						break;
					}
				}
				continue;
				//goto here;
			}
			int L=0, R=l-1;
			while(L<R)
			{
				int Mid=(L+R+1)>>1;
				if(query(Mid,r)==i)
				{
					R=Mid-1;
				}
				else
				{
					L=Mid;
				}
			}
			ans[L]=i;
			l=L;
		}
		//here:
		//std::cout << " " << l << " " << r << " " << Max << "\n";
        //for(int j=0;j<n;j++)
        //{
			//std::cout << ans[j] << " ";
		//}
		//std::cout << "\n";
	}
	return ans;
}
