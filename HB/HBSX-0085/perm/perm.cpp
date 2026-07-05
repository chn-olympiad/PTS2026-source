#include "perm.h"
void init(int c,int t)
{
	return;
}
std::vector <int> perm (int n)
{
	int p[2505][2505],num[1000001];
	std::vector <int > t(n+1);
	for(int i=0;i<n;i++)
	{
		for(int j=i+1;j<n;j++)
		{
			for(int k=i+1;k<j;k++)
			{
				if(p[i][k]==p[k][j]&&p[i][k]!=0)
				{
					p[i][j]=p[i][k];
				}
				else
				{
					p[i][j]=query(i,j);
				}
			}
			
		}
	}
	for(int i=1;i<n;i++)
	{
		for(int j=i+1;j<n;j++)
		{
			if(p[i-1][j]!=p[i][j])
			{
				t[i]=p[i][j];
				num[p[i][j]]=1;
			}
			if(p[i][j+1]!=p[i][j])
			{
				t[j]=p[i][j];
				num[p[i][j]]=1;
			}
		}
	}
	int x=0;
	for(int i=0;i<n;i++)
	{
		if(t[i]==0)
		{
			while(num[x]!=0)
			{
				x++;
			}
			t[i]=x;
		}
	}
	return t;
}
