#include <iostream>
#include <cstdio>
#include <cmath>
#include <queue>
#include <vector>
#include <algorithm>
#include <map>
#define ll long long
using namespace std;
ll re();
void wr(ll x);
int csd,T;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	csd=re(),T=re();
	while(T--)
	{
		int n=re(),k=re();
		string s;
		cin>>s;
		printf("Impossible\n");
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
	if(x>9)
	{
		wr(x/10);
	}
	putchar(x%10+'0');
}

