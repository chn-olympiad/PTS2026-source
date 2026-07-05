#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define N 30010
int a[N],b[N],ans[N];
stack <int> s;
void init(int c,int t)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	while(!s.empty()) s.pop();
	return;
}
vector <int> perm(int n)
{
	a[n-1]=n;
	b[0]=n;
	int ll=0;
	for(int i=n-2;i>=0;i--)
	{
		a[i]=query(0,i);
		if(a[i]==0)
		{
			ll=i+1;
			break;
		}
	}
	for(int i=1;i<=ll;i++) b[i]=query(i,n-1);
	int l=ll,r=ll;
	ans[ll]=0;
	for(int i=1;i<=n-1;i++)
	{
		while(a[r]<=i)
		{
			r++;
			s.push(r);
		}
		while(b[l]<=i)
		{
			l--;
			s.push(l);
		}
		ans[s.top()]=i;
		s.pop();
	}
	vector <int> p;
	for(int i=0;i<=n-1;i++) p.push_back(ans[i]);
	return p;
}
//100
