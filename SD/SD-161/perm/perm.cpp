#include "perm.h"
int ans[1000009];
std::vector<int>va;
void init(int c,int t)
{
	return;
}
std::vector<int> perm(int n)
{
	int l=0,r=n-1,mid=0,re=0,cnt=0,nowx=0,lx=0,rx=0,midx=0;
	va.clear();
	while(r-l>0)
	{
		mid=(l+r)>>1;
		re=query(l,mid);
		if(re==0)
		{
			l=mid+1;
		}
		else
		{
			r=mid;
		}
	}
	ans[l]=-1;
	while(r-l+1<n)
	{
	//	cout<<"now"<<' '<<l<<' '<<r<<endl;
		if(l>0&&r<n-1)
		{
			re=query(0,r);
		}
		if(r==n-1||re-1>cnt)
		{
			int nxt=0,pla=0;
			lx=0,rx=l-1;
			while(rx-lx>=0)
			{
				midx=(lx+rx)>>1;
		//		cout<<"ask ";
				re=query(midx,r);
				if(re-1>cnt)
				{
					nxt=re-1;
					pla=midx;
					lx=midx+1;
				}
				else
				{
					rx=midx-1;
				}
			}
			for(int i=pla;i<=r;i++)
			{
				if(ans[i]==0)
				{
					cnt++;
					ans[i]=cnt;
					if(cnt>=nxt)
					{
						break;
					}
				}
			}
			l=pla;
		}
		else
		{
			int nxt=0,pla=0;
			lx=r+1,rx=n-1;
			while(rx-lx>=0)
			{
				midx=(lx+rx)>>1;
			//	cout<<"ask "<<' '<<lx<<' '<<rx<<' '<<midx<<endl;
				re=query(l,midx);
				if(re-1>cnt)
				{
					nxt=re-1;
					pla=midx;
					rx=midx-1;
				}
				else
				{
					lx=midx+1;
				}
			}
			for(int i=pla;i>=l;i--)
			{
				if(ans[i]==0)
				{
					cnt++;
					ans[i]=cnt;
					if(cnt>=nxt)
					{
						break;
					}
				}
			}
			r=pla;
		}
	}
	for(int i=r;i>=l;i--)
	{
		if(ans[i]==0)
		{
			cnt++;
			ans[i]=cnt;
		}
	}
	for(int i=l;i<=r;i++)
	{
		if(ans[i]<0)
		{
			ans[i]=0;
		}
		va.push_back(ans[i]);
	}
	for(int i=0;i<=n+1;i++)
	{
		ans[i]=0;
	}
	return va;
//	return std::vector<int>{4, 2, 5, 3, 0, 1};
}
