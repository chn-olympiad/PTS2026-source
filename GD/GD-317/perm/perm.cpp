#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
bitset<30005>bx;
int ID,top,a[30005],sta[30005];
vector<pair<int,int> >vx;
unordered_map<int,int>mp[30005];
void init(int c,int t)
{
	ID=c;
}
int Query(int l,int r)
{
	if(mp[l].count(r))
		return mp[l][r];
	return mp[l][r]=query(l,r);
}
vector<int>perm(int n)
{
	vector<int>ans(n,0);
	for(int i=0;i<=n;i++)
		mp[i].clear();
	bx=0;vx.clear();
	int pre=1e9,ps=-1;
	for(int i=1;i<n;i++)
	{
		int x=Query(i,n-1);
		if(!x)
		{
			ans[i-1]=0,ps=i-1,bx[0]=1;
			break;
		}
		else if(x<pre)
			ans[i-1]=x,pre=x,bx[x]=1;
		else
			vx.push_back({pre,i-1});
	}
	pre=1e9;
	for(int i=n-1;i>ps;i--)
	{
		int x=Query(0,i-1);
		if(x<pre)
			ans[i]=x,pre=x,bx[x]=1;
		else
			vx.push_back({pre,i});
	}
	sort(vx.begin(),vx.end());
	int now=0;
	for(int i=0;i<(int)vx.size();i++)
	{
		while(bx[now])
			now++;
		ans[vx[i].second]=now,bx[now]=1;
	}
	return ans;
}
/*
grader.cpp -o perm -std=gnu++14 -O2 -static 
*/
