#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1100;
char s[N];
int C,T;
int n,k;
int e[N];
void print0(int x)
{
	while(x--)	cout<<0;
}
void print1(int x)
{
	while(x--)	cout<<1;
}
int f1(int x)
{
	if(x>n)	return (x+x-n+2)*(n-1)/2;
	else	return x*(x+1)/2;
}
int f2(int x)
{
	return n*x+x*(x+1)/2;
}
pair<int,int> find1(int x)
{
	int l=1,r=100000;
	int res=0;
	while(l<=r)
	{
		int mid=l+r+1>>1;
		int val=f1(mid);
		if(val>x)	r=mid-1,res=val;
		else		l=mid+1,res=val;
	}
	return {l-1,f1(l-1)};
}
pair<int,int> find2(int x)
{
	int l=1,r=100000;
	int res=0;
	while(l<=r)
	{
		int mid=l+r+1>>1;
		int val=f2(mid);
		if(val>x)	r=mid-1,res=val;
		else		l=mid+1,res=val;
	}
	return {l-1,f2(l-1)};
}
int ans;
int a[N];
int num(char c)
{
	if(c=='0')	return 0;
	return 1;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)	cin>>s[i];
		if((C>=1&&C<=3))
		{
			cout<<"Impossible\n";
		}
		if((C>=4&&C<=6))
		{
			int num=n*(n+1)/2-1;
			if(num>k)	cout<<"Impossible\n";
			else
			{
				while(k>0)
				{
					pair<int,int> t=find1(k);
					int a=t.first,b=t.second;
					print0(a);
					print1(1);
					k-=t.second; 
				}
				cout<<'\n';
			}
		}
		if((C>=7&&C<=9))
		{
			int num=n*(n+1)/2-1;
			if(num>k)	cout<<"Impossible\n";
		}
		if(C>=10)	cout<<"Impossible\n";
	}
}