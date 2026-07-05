#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cmath>
#include<string>
#include<cstring>
#include<queue>
using namespace std;
const int P=998244353;
int c,T;
int n;
struct ss//a1/a2
{
	int a1,a2;	
};
int gcd(int x,int y)
{
	if(x%y==0)return y;
	else return gcd(y,x%y);
}
ss add(int a1,int a2,int a3,int a4)//a1/a2+a3/a4
{
	ss ans={a1*a4+a3*a2,a2*a4};
	int x=gcd(ans.a1,ans.a2);
	ans.a1/=x;ans.a2/=x;
	return ans;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
	}
	return 0;
}
