#include <bits/stdc++.h>
#include "perm.h"
const int siz=3e4+10;
int ans[siz],tp=0,m,zer=-1;
std::unordered_map<int,int> mp;
void init(int c,int t){tp=c;return;}
std::vector<int> res;
std::unordered_set<int> st;
int qr(int l,int r)
{
//	std::cerr<<l<<' '<<r<<'\n';
	if(!mp.count(l*m+r))mp[l*m+r]=query(l,r);
	return mp[l*m+r];
}
void find_ze(int n)
{
	int l=0,r=n-1,ans=-1;
	while(l<=r)
	{
		int mid=(l+r)/2;
		if(qr(0,mid))ans=mid,r=mid-1;
		else l=mid+1;
	}
	zer=ans;
}
void sol_a(int n)
{
	int ml=zer,mr=zer,cf=0;
	for(int i=1;i<n;)
	{
		int whi=(mp.count(ml*n+n-1)?(qr(ml,n-1)>i):(qr(0,mr)<=i));
	//	std::cerr<<i<<' '<<whi<<' '<<ml<<' '<<mr<<' '<<qr(ml,n-1)<<'\n';
		if(!whi)
		{
			while(ml>=1&&qr(ml-1,mr)<=i)st.insert(--ml),cf++;
			ans[--ml]=i++;
			int va=qr(ml,mr);
		//	std::cerr<<va<<' '<<i<<'\n';
			while(i<va)
			{
				int x=*st.begin();
				ans[x]=i++,st.erase(x),cf++;
			}
		}
		else
		{
			while(mr+1<n&&qr(ml,mr+1)<=i)st.insert(++mr),cf++;
			ans[++mr]=i++;
			int va=qr(ml,mr);
			while(i<va)
			{
				int x=*st.begin();
				ans[x]=i++,st.erase(x),cf++;
			}
		}
	}
//	for(int i=0;i<n;i++)std::cerr<<ans[i]<<' ';
//	std::cerr<<'\n';
}
void sol_b(int n)
{
	int ml=zer,mr=zer,cf=0;
	for(int i=1;i<n;i++)
	{
		int whi=(mp.count(ml*n+mr+1)&&mr+1<n||!ml?(qr(ml,mr+1)>i):(qr(ml-1,mr)<=i));
	//	std::cerr<<i<<' '<<whi<<' '<<ml<<' '<<mr<<' '<<qr(ml,n-1)<<'\n';
		if(!whi)ans[--ml]=i;
		else ans[++mr]=i;
	}
//	for(int i=0;i<n;i++)std::cerr<<ans[i]<<' ';
//	std::cerr<<'\n';
}
std::vector<int> perm(int n)
{
	m=n;
	zer=-1;find_ze(n);ans[zer]=0;res.clear();
	if(tp!=11&&tp!=12)sol_a(n);
	else sol_b(n);
	for(int i=0;i<n;i++)res.push_back(ans[i]),ans[i]=0;
	st.clear(),mp.clear();
	return res;
}
//why checker O(n^3)????????