#include "perm.h"
#include<iostream>
const int N=207;
int res[N][N];
std::vector<int>ans;
std::vector<int>num;
int bz[N][N];
int chk[N],st[N],op;
void init(int c, int t) {
    return;
}
void dfs(int x,int mb)
{
	if(op)
	return;
	if(x==mb)
	{	
		int ok=1;
		for(int i=0;i<mb;i++)
		{
			for(int j=0;j<mb;j++)
			st[j]=0;
			int idx=0;
			for(int j=i;j<mb;j++)
			{
				st[num[j]]=1;
				while(st[idx])
				idx++;
				if(bz[i][j]!=idx)
				{
					ok=0;
					break;
				}
			}
			if(!ok)
			break;
		}
		if(ok)
		{
			op=1;
			ans=num;
		}
		return ;
	}
	for(int i=0;i<mb;i++)
	{
		if(chk[i]==0)
		{
			chk[i]=1;
			num.push_back(i);
			dfs(x+1,mb);
			chk[i]=0;
			num.pop_back();
		}
	}
}
std::vector<int> perm(int n) {
	op=0;
   for(int i=0;i<n;i++)
   {
   	for(int j=i;j<n;j++)
   	{
   		bz[i][j]=query(i,j);
   	
   		//std::cout<<bz[i][j]<<' '; 
	}
   	
   }
   ans.clear();
	dfs(0,n);	

//	for(int i=0;i<n;i++)
//	ans.push_back(0);
	return ans;
}



