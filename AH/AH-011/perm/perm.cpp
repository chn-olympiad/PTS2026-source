#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c,int t)
{
	srand(time(0));
	C=c;
	return;
}
vector<int> perm(int n)
{
	vector<int> ans;
	for(int i=1;i<=n;i++)
		ans.push_back(-1);
	if(C>=9&&C<=10)
	{
		ans[0]=0;
		int zc=1;
		for(int i=1;i<=n-1;i++)
		{
			int dd=query(0,i);
			if(dd!=zc)
			{
				ans[i]=zc;
				zc++;
				for(int j=1;j<=i;j++)
				{
					if(zc==dd) break;
					if(ans[j]!=-1) continue;
					ans[j]=zc;
					zc++;
				}
			}
		}
		return ans;
	}
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(query(0,mid)) r=mid;
		else l=mid+1;
	}
	int z=l,zl=z,zr=z,zc=1,dt=0;
	char dir='?';
	bool ls=false;
	ans[z]=0;
	if(C>=11&&C<=12)
	{
		while(zc!=n)
		{
			if(zr==n-1)
			{
				ans[zl-1]=zc;
				zc++;
				zl--;
				continue;
			}
			if(zl==0)
			{
				ans[zr+1]=zc;
				zc++;
				zr++;
				continue;
			}
			int w=rand()&1;
			if(w)
			{
				int ss=query(zl,n-1);
				if(ss>zc)
				{
					while(zc!=ss)
					{
						ans[zr+1]=zc;
						zc++;
						zr++;
					}
					if(zl!=0)
					{
						ans[zl-1]=zc;
						zc++;
						zl--;
					}
				}
				if(ss==zc)
				{
					ans[zl-1]=zc;
					zc++;
					zl--;
				}
			}
			if(!w)
			{
				int ss=query(0,zr);
				if(ss>zc)
				{
					while(zc!=ss)
					{
						ans[zl-1]=zc;
						zc++;
						zl--;
					}
					if(zr!=n-1)
					{
						ans[zr+1]=zc;
						zc++;
						zr++;
					}
				}
				if(ss==zc)
				{
					ans[zr+1]=zc;
					zc++;
					zr++;
				}
			}
		}
	}
	while(zc!=n)
	{
		if(zc>dt)
		{
			if(!ls||zc-dt>1) dir='?';
			if(ls&&zc-dt==1)
			{
				dir=(int)'L'+(int)'R'-(int)dir;
				dt++;
				ls=false;
			}
		}
		if(dir=='?')
		{
			int w=rand()&1;
			if(w)
			{
				int ss=query(zl,n-1);
				if(ss>zc)
				{
					dir='R';
					dt=ss-1;
					ls=true;
				}
				if(ss==zc)
				{
					dir='L';
					dt=zc;
				}
			}
			if(!w)
			{
				int ss=query(0,zr);
				if(ss>zc)
				{
					dir='L';
					dt=ss-1;
					ls=true;
				}
				if(ss==zc)
				{
					dir='R';
					dt=zc;
				}
			}

		}
		int dd=0;
		if(dir=='R')
		{
			int g=1;
			dd=query(zl,zr+1);
			while(dd==zc)
			{
				g<<=1;
				dd=query(zl,min(zr+g,n-1));
			}
			for(int i=g>>1;i>=1;i>>=1)
			{
				g-=i;
				int ee=dd;
				dd=query(zl,min(zr+g,n-1));
				if(dd==zc)
				{
					g+=i;
					dd=ee;
				}
			}
			zr+=g;
			ans[zr]=zc;
			zc++;
		}
		if(dir=='L')
		{
			int g=1;
			dd=query(zl-1,zr);
			while(dd==zc)
			{
				g<<=1;
				dd=query(max(zl-g,0),zr);
			}
			for(int i=g>>1;i>=1;i>>=1)
			{
				g-=i;
				int ee=dd;
				dd=query(max(zl-g,0),zr);
				if(dd==zc)
				{
					g+=i;
					dd=ee;
				}
			}
			zl-=g;
			ans[zl]=zc;
			zc++;
		}
		for(int i=zl;i<=zr;i++)
		{
			if(zc==dd) break;
			if(ans[i]!=-1) continue;
			ans[i]=zc;
			zc++;
		}
		if(zr==n-1)
		{
			dt=n;
			dir='L';
		}
		if(zl==0)
		{
			dt=n;
			dir='R';
		}
	}
	return ans;
}
// 08:30 - 09:10, [60, 72] points
// 11:10 - 11:30, [66, 77] points
// 11:30 - 11:40, [68, 80] points
// 11:40 - 12:10, [68, 82] points
// 12:10 - 12:20, [73, 84] points
// 12:20 - 12:50, [77, 86] points

