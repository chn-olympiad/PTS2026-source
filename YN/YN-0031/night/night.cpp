#include<bits/stdc++.h>
using namespace std;
#define int long long
int len,b[250];
bool b1[250];
stack<int> l,r;
int pow1(int n)
{
	int ans=1;
	for(int i=0;i<n;i++)
	{
		ans*=2;
	}
	return ans;
}
void change1(int n)
{
	for(len=0;n!=0;len++)
	{
		b1[len]=n%2;
		n/=2;
	}
	return;
}
void a1()
{
	int m,n;
	cin>>n>>m;
	int t=n-m;
	for(int i=0;i<n;i++)
	{
		int x;
		cin>>x;
		r.push(x);
	}
	for(int i=0;i<m;i++)
	{
		cin>>b[i];
	}
	for(int i=0;i<pow1(t);i++)
	{
		change1(i);
		for(int j=0;j<t-len;j++)
		{
			cout<<b1[j]+1<<endl;		
		}
	}
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    for(int i=0;i<t;i++)
    {
		a1();
	}
    return 0;
}
