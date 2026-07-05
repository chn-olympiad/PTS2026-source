#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
    return;
}
int wei0,a[300100],b[300100],tt,nn;
vector<int >h;
void fen(int l,int r,int mx)
{
	if(l==0&&r==nn-1)return;
	int u=0;
	//cout<<1<<" "<<r<<"  ___1"<<endl;
	if(query(0,r)>mx)
	{
		u=l;
		int s;
		for(int i=25;i>=0;i--)
			if((u-(1<<i))>=0)
			{//cout<<u-(1<<i)<<" "<<r<<"_____2"<<endl;
				int d=query(u-(1<<i),r);
				
				if(d<=mx)
					u-=(1<<i),
					s=d;
			}
		u--;
		for(int i=u+1;i<l;i++)
			b[++tt]=i;
		a[u]=mx;
	}
	else
	{
		u=r;
		int s;
		for(int i=25;i>=0;i--)
		if((u+(1<<i))<nn)
		{//cout<<l<<" "<<(u+(1<<i))<<"______3"<<endl;
			int d=query(l,u+(1<<i));
			
			if(d<=mx)
				u+=(1<<i),
				s=d;
		}
		u++;
		for(int i=r+1;i<u;i++)
			b[++tt]=i;
		a[u]=mx;
	}
//	cout<<min(u,l)<<" "<<max(u,r)<<"_______4"<<endl;
	int v=query(min(u,l),max(u,r));
	
	for(int i=mx+1;i<v;i++)
		a[b[tt--]]=i;
	fen(min(u,l),max(u,r),v);
}
std::vector<int> perm(int n) {
	h.clear();
	nn=n;
	tt=0;
    for(int i=0;i<n;i++)
		if(query(i,i)==1)
		{
			wei0=i;
			break;
		}
	a[wei0]=0;
	fen(wei0,wei0,1);
	for(int i=0;i<n;i++)
	{
		h.push_back(a[i]);
	//	cout<<a[i]<<" ";
	}
//	cout<<endl;
	return h;
}
