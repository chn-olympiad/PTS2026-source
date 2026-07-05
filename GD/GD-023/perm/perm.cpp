#include "perm.h"
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
#define N 30010
bool vis[N];
void init(int c,int t)
{
	
}
vector<int> perm(int n)
{
	vector<int> ans(n);
	for(int i=0;i<n;i++)
	 ans[i]=-1;
	int all=n;
	int att=all,las=all;
	int l=0,r=n-1,op=0;
	int nxtl=0,nxtr=n-1;
	int qwql=n,qwqr=n;
	while(l<r)
	{
//		cerr<<"::"<<l<<" "<<r<<endl;
		if(op==0)
		{
//			cerr<<"Query "<<l+1<<" "<<r<<endl;
			int res=query(l+1,r);
			if(res<qwql)
			{
//				cerr<<"L: "<<"a "<<l<<"="<<res<<endl;
				ans[l]=res;
				qwql=res;
				if(res<att)
				{
					op^=1;
					r=nxtr;
					nxtl=l+1;
					att=res;
				}
				else
				{
					l++;
					las=res;
				}
			}
			else
			{
				l++;
			}
		}
		else
		{
//			cerr<<"Query "<<l<<" "<<r-1<<endl;
			int res=query(l,r-1);
			if(res<qwqr)
			{
//				cerr<<"R: "<<"a "<<r<<"="<<res<<endl;
				ans[r]=res;
				qwqr=res;
				if(res<att)
				{
					op^=1;
					l=nxtl;
					nxtr=r-1;
					att=res;
				}
				else
				{
					r--;
					las=res;
				}
			}
			else
			{
				r--;
			}
		}
	}
	int pos=-1;
	for(int i=0;i<n;i++)
	if(ans[i]==0)
	{
		pos=i;
		break;
	}
	if(pos==-1)
	{
		pos=0;
//		cerr<<"did not find 0"<<endl;
//		exit(114);
	}
//	cerr<<"ORI::";
//	for(int i=0;i<n;i++)
//	 cerr<<ans[i]<<" ";
//	cerr<<endl;
	for(int i=0;i<n;i++)
	 vis[i]=false;
	for(int i=0;i<n;i++)
	if(ans[i]!=-1)
	 vis[ans[i]]=true;
	vector<int> b;
	for(int i=0;i<n;i++)
	if(!vis[i])
	 b.push_back(i);
	sort(b.begin(),b.end());
	vector<pair<int,int> > g;
	for(int i=0;i<n;i++)
	if(ans[i]>0)
	 g.push_back(make_pair(ans[i],i));
	sort(g.begin(),g.end());
	reverse(g.begin(),g.end());
	for(pair<int,int> w:g)
	{
//		cerr<<"w::"<<w.first<<" "<<w.second<<endl;
		if(w.second<pos)
		{
			for(int i=w.second+1;i<pos;i++)
			{
				if(ans[i]!=-1)
				 break;
				ans[i]=b.back();
				b.pop_back();
			}
		}
		if(w.second>pos)
		{
			for(int i=w.second-1;i>pos;i--)
			{
				if(ans[i]!=-1)
				 break;
				ans[i]=b.back();
				b.pop_back();
			}
		}
	}
//	cerr<<"result::"<<endl;
//	for(int i=0;i<n;i++)
//	 cerr<<ans[i]<<" ";
//	cerr<<endl;
	return ans;
}
