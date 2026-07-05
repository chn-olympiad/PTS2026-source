#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,a[19],b[19];
int bz[19][19];
int bb[30009];
void init(int c,int t)
{
	C=c;
	return ;
}
vector<int> perm(int n)
{
    if(C<=3)
    {
    	for(int l=0;l<n;l++)
    		for(int r=l;r<n;r++)
    			bz[l][r]=query(l,r);
    	int jl=0;
    	for(int i=0;i<n;i++)
    		if(bz[i][i]!=0) jl=i;
    	for(int i=1;i<n;i++) a[i]=i;
    	do{
    		for(int i=0;i<jl;i++)
    			b[i]=a[i+1];
    		b[jl]=0;
    		for(int i=jl+1;i<n;i++)
    			b[i]=a[i];
    		bool s[10]={0,0,0,0,0,0,0,0,0,0};
    		bool complete=1;
    		for(int l=0;l<n;l++)
    		{
    			bool flag=1;
    			for(int j=0;j<n;j++) s[j]=0;
    			s[b[l]]=1; int num=0;
    			while(s[num]&&num<n) num++;
				for(int r=l+1;r<n;r++)
				{
					s[b[r]]=1;
					while(s[num]&&num<n) num++;
					if(bz[l][r]!=num) 
						{flag=0;break;}
				} 
				if(!flag) {complete=0;break;}
			}
			if(complete) break;
		}while(next_permutation(a+1,a+n));
		vector<int> ans(n);
		ans.clear();
		for(int i=0;i<n;i++)
			ans.push_back(b[i]);
		return ans;
	}
    else if(C>=9&&C<=10)
    {
    	for(int i=0;i<n;i++)
    		bb[i]=0;
    	int goal=1,h=1;
    	for(int r=1;r<n;r++)
    	{
    		int u=query(0,r);
    		if(u>goal)
    		{
				bb[r]=goal; goal++;
    			while(goal<u&&h<n)
    			{
    				if(bb[h]) 
					{
						h++;
						continue;
					}
    				bb[h]=goal;
    				goal++; h++;
				}
			}
		}
		vector<int> ans(n);
		ans.clear();
		for(int i=0;i<n;i++)
			ans.push_back(bb[i]);
		return ans;
	}
	vector<int> ans(n);
	ans.clear();
	for(int i=0;i<n;i++)
		ans.push_back(i);
	return ans;
}
