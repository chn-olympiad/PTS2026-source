#include "perm.h"
#include<cstdio>
int opid,tt,s[30005];bool f[30005];
void init(int c,int t){opid=c,tt=t;}
std::vector<int>ans;
std::vector<int>perm(int n)
{
	ans.resize(n);int wh=0;
	for(int i=0;i<n;i++)
	f[i]=s[i]=0,ans[i]=-1;
	s[n-2]=query(0,n-2);
	ans[n-1]=s[n-2],f[ans[n-1]]=1;
	for(int i=n-3;i>=0;i--)
	{
		s[i]=query(0,i);
		if(s[i]!=s[i+1])
		{
			ans[i+1]=s[i],f[ans[i+1]]=1;
			if(!ans[i+1]) {wh=i+1;break;}
		}
	}if(s[0]!=0&&f[0]==0) ans[0]=0,f[0]=1,wh=0;
	s[wh]=query(wh,n-1);
	for(int i=wh-1;i>=1;i--)
	{
		s[i]=query(i,n-1);
		if(s[i]!=s[i+1])
		ans[i]=s[i+1],f[ans[i]]=1;
	}if(ans[0]==-1) ans[0]=s[1],f[ans[0]]=1;
	//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
	int i=1,l=wh-1,r=wh+1;
	while(l>=0&&ans[l]!=-1) l--;
	while(r<n&&ans[r]!=-1) r++;
	int ll=l,rr=r;
	while(ll-1>=0&&ans[ll-1]==-1) ll--;
	while(rr+1<n&&ans[rr+1]==-1) rr++;
	while(l>=0||r<n)
	{
		while(i<n&&f[i]) i++;
		if(l>=0&&(r==n||ans[ll-1]<ans[rr+1]))
		{
			for(int j=l;j>=ll;j--)
			{
				while(i<n&&f[i]) i++;
				ans[j]=i,f[i]=1;
			}l=ll-1;while(l>=0&&ans[l]!=-1) l--;
			ll=l;while(ll-1>=0&&ans[ll-1]==-1) ll--;
		}
		else
		{
			for(int j=r;j<=rr;j++)
			{
				while(i<n&&f[i]) i++;
				ans[j]=i,f[i]=1;
			}r=rr+1;while(r<n&&ans[r]!=-1) r++;
			rr=r;while(rr+1<n&&ans[rr+1]==-1) rr++;
		}
	}
	return ans;
}
