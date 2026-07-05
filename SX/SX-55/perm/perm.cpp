#include<bits/stdc++.h>
#include "perm.h"
#define ll int
using namespace std;
ll lpos[100005],rpos[100005],vis[100005],flag13=0,cnt=0;
//ll a[100005],c[100005];
void init(int c,int t)
{
	flag13=1;
	return ;
}
//ll cc,t,nn;
//int query(ll l,ll r)
//{
//	cnt++;
//	for(ll i=0;i<nn;i++) c[i]=0;
//	for(ll i=l;i<=r;i++) c[a[i]]=1;
//	for(ll i=0;i<=nn;i++)
//	{
//		if(c[i]==0) return i;
//	}
//}
//int query2(ll l,ll r)
//{
//	for(ll i=0;i<nn;i++) c[i]=0;
//	for(ll i=l;i<=r;i++) c[vis[i]]=1;
//	for(ll i=0;i<=nn;i++)
//	{
//		if(c[i]==0) return i;
//	}
//}
vector<int> perm(int n)
{
	if(flag13==1)
	{
		for(ll i=0;i<n;i++) vis[i]=lpos[i]=rpos[i]=-1;
		ll l=-1,r=-1;
		for(ll i=0;i<n;i++)
		{
			if(query(i,i)==1)
			{
				l=r=i;
				vis[i]=0;
				break;
			}
		}
		ll nowfnd=1,lnowfnd=0;
		while(!(l==0&&r==n-1))
		{
			bool flag=0;
			for(ll i=l-1;i>=0;i--)
			{
				ll q=query(i,r);
				if(q>nowfnd)
				{
					l=i;
					vis[i]=nowfnd;
					lnowfnd=nowfnd;
					nowfnd=q;
					flag=1;
					break;
				}
			}
			for(ll i=r+1;i<n;i++)
			{
				if(flag) break;
				ll q=query(l,i);
				if(q>nowfnd)
				{
					r=i;
					vis[i]=nowfnd;
					lnowfnd=nowfnd;
					nowfnd=q;
					flag=1;
					break;
				}
			}
			for(ll i=lnowfnd+1;i<nowfnd;i++)
			{
				lpos[i]=l;
				rpos[i]=r;
			}
		}
		ll llpos=-1,lrpos=-1,lastp=-1;
		for(ll i=0;i<n;i++)
		{
			if(lpos[i]!=-1)
			{
				ll bg=lpos[i];
				if(lpos[i]==llpos&&rpos[i]==lrpos) bg=max(bg,lastp);
				else
				{
					llpos=lpos[i];
					lrpos=rpos[i];
				}
				for(ll j=bg;j<=rpos[i];j++)
				{
					if(vis[j]==-1)
					{
						vis[j]=i;
						lastp=j;
						break;
					}
				}
			}
		}
		vector<ll> ans;
		for(ll i=0;i<n;i++) ans.push_back(vis[i]);
		return ans;
	}
}
//要取掉include的注释！！！！！！！！！！
//要注释掉主函数和query！！！！！！！！！

//int main()
//{
//	cin>>cc>>t;
//	init(cc,t);
//	while(t--)
//	{
//		cin>>nn;
//		for(ll i=0;i<nn;i++) cin>>a[i];
//		cnt=0;
//		perm(nn);
//		bool flag=1;
//		ll i,j;
//		cout<<cnt<<endl;
//		for(i=0;i<nn;i++)
//		{
//			for(j=0;j<nn;j++)
//			{
//				if(query(i,j)!=query2(i,j))
//				{
//					flag=0;
//					break;
//				}
//			}
//			if(!flag) break;
//		}
//		if(!flag)
//		{
//			cout<<"Wrong"<<endl;
//			for(ll i=0;i<nn;i++) cout<<vis[i]<<" ";
//			cout<<endl;
//			for(ll i=0;i<nn;i++) cout<<a[i]<<" ";
//			cout<<endl<<i<<" "<<j;
//			return 0;
//		}
//		else cout<<"Correct"<<endl;
//	}
//}