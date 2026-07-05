#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define N 40010
#define pii pair<int,int>
#define pb push_back
#define vi vector<int>
vi ans;
int a[N],p[N],nn,C;
unordered_map<int,int>mp;
//int query(int l,int r){assert(l<=r);cout<<l<<" "<<r<<'\n';int x;cin>>x;return x;}
int que(int l,int r)
{
	int x=l*nn+r;
	if(mp.find(x)==mp.end()) mp[x]=query(l,r);
	return mp[x];
}
vi s;
vi perm(int n)
{
	nn=n-1;
	ans.clear(),mp.clear(),s.clear();
	for(int i=0;i<=n;i++) a[i]=p[i]=-1;
	int L=0,R=n-1;
	a[L]=que(1,n-1),p[a[L]]=L,a[R]=que(0,n-2),p[a[R]]=R;
	int op=n;
	while(L+1<R)
	{
		if(a[L]>a[R])
		{
			while(L<R)
			{
				op=min(op,a[L]),L++;
				if(L==R) break;
				int x=que(L+1,R);
				if(x==op||p[x]!=-1)
				{
					while(p[nn]!=-1)nn--;
					a[L]=nn,p[nn]=L;
				}
				else {a[L]=x,p[x]=L;break;}
			}
		}
		//4 2 3 5 0 1
		else
		{
			int op=a[R];
			while(L<R)
			{
				op=min(op,a[R]),R--;
				if(L==R) break;
				int x=que(L,R-1);
				if(x==op||p[x]!=-1)
				{
					while(p[nn]!=-1)nn--;
					a[R]=nn,p[nn]=R;
				}
				else {a[R]=x,p[x]=R;break;}
			}
		}
	}
	for(int i=0;i<n;i++) ans.pb(a[i]);
	return ans;
}
void init(int c,int t)
{
	C=c;
}
/*int main()
{
	int c,t;
	cin>>c>>t;
	init(c,t);
	while(t--)
	{
		int n;
		cin>>n;
		vi x=perm(n);
		for(int i:x) cout<<i<<' ';
		cout<<'\n';
	}
}
*/
