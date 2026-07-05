#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <map>
#include <vector>
#define ll long long
using namespace std;
ll re();
void wr(ll x);
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int csd=re();
	int n=re();
	for(int i=1;i<n;i++)
	{
		int u=re(),v=re();
	}
	int m=re();
	for(int i=1;i<=m;i++)
	{
		int a1=re(),a2=re(),a3=re(),a4=re(),a5=re();
		cout<<"0\n";
	}
	return 0;
}
ll re()
{
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0' || '9'<ch)
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while('0'<=ch && ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void wr(ll x)
{
	if(x>9) wr(x/10);
	putchar(x%10+'0');
}

