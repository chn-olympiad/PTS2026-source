/*
∑¿Œ±±Í ∂£∫JZOI-zhw ^_^
*/
#include<bits/stdc++.h>
using namespace std;
const int N=210;
int n,m,a[N],b[N];
bool check(int len)
{
	int cnt=0;
	bool fl=0;
	for(int i=0;i<len;i++)
	{
		int j=0;
		while(j<n&&i+j<len&&b[i+j]<=a[j])
		{
			if(b[i+j]<a[j])
			{
				cnt+=len-i-j;
				break;
			}
			cnt++,j++;
		}
		//cout<<i<<" "<<j<<" "<<b[i+j]<<" "<<a[j]<<"\n";
		if(j==n)
		{
			fl=1;
			cnt--;
		}
	}
	//cout<<cnt<<"\n";
	if(cnt==m&&fl) return 1;
	return 0;
}
void solve0()
{
	int cnt=n,res=0;
	for(int i=1;i<=n;i++)
	{
		res+=min(n-1,n-i+1);
	}
	if(res>m)
	{
		cout<<"Impossible\n";
		return ;
	}
	for(int i=1;i<=n;i++) cout<<0;
	while(res!=m)
	{
		int add=min(n-1,cnt+1);
		if(res+add>m)
		{
			cout<<1;
			cnt=0;
		}
		else
		{
			cout<<0;
			res+=add;
		}
	}
	cout<<"\n";
}
void solve()
{
	cin>>n>>m;
	bool f0=1;
	for(int i=0;i<n;i++)
	{
		char c;
		cin>>c;
		a[i]=c-'0';
		if(a[i]!=0) f0=0;
	}
	if(f0)
	{
		solve0();
		return ;
	}
	if(n>=30)
	{
		cout<<"Impossible\n";
		return ;
	}
	for(int k=n;k<=15;k++)
	for(int i=0;i<(1<<k);i++)
	{
		for(int j=0;j<k;j++)
		{
			b[j]=(i>>j)&1;
			//cout<<b[j];
		}
		//cout<<"\n";
		if(check(k))
		{
			for(int j=0;j<k;j++) cout<<b[j];
			cout<<"\n";
			return ;
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
/*
0 5
1 1
1
1 156
0
3 9
101
4 17
1100
4 20
1100

0 1
3 9
101

*/
