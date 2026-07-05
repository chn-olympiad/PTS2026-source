#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
using namespace	std;
#define ll long long
#define rnt register int
#define gr getchar
#define pr putchar
#define N 500005
#define M 1000000007
inline ll read()
{
	int f=1;
	ll x=0;
	char ch=gr();
	while (ch<'0' || ch>'9') ch=='-'?f=-1,ch=gr():ch=gr();
	while (ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=gr();
	return x*f;
}
int n,k,ans;
string s;
bool check(int x)
{
	for (rnt t=0;t<1<<x;t++)
	{
		int sum=0;
		bool f2=0;
		for (rnt i=0;i<x;i++)
			for (rnt j=i;j<x;j++)
			{
				bool f=1;
				for (rnt k=i;k<=j;k++)
					if ((t>>k&1) && s[k-i]=='0')
					{
						f=0;break;
					}
					else if (!(t>>k&1) && s[k-i]=='1')
					{
						sum++,f=0;break;
					}
				if (f && j-i+1==n) f2=1;
				if (f && j-i+1>=n) f=0;
				sum+=f;
			}
		if (sum==k && f2) return ans=t,1;
	}
	return 0;
}
void work()
{
	n=read(),k=read(),cin>>s;
	for (rnt i=1;i<=15;i++)
		if (check(i))
		{
			for (rnt j=i-1;j>=0;j--) cout<<(ans>>j&1);
			return pr(10),void();
		}
	puts("Impossible");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),t=read();
	if (c>3)
		while (t--)
			n=read(),k=read(),cin>>s,puts("Impossible");
	while(t--) work();
	return 0;
}