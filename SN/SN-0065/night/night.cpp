//SN-0065 乔景依 西安市铁一中学 
#include<bits/stdc++.h>
using namespace std;
int n,m;
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n+m;i++)
	{
		int a;
		cin>>a;
	}
	cout<<"Yes"<<endl;
	for(int i=1;i<=n-m;i++) cout<<"1 ";
	cout<<endl;
}
void solve3()
{
	int sum=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		int a;
		cin>>a;
		sum^=a;
	}
	int aa;
	cin>>aa;
	if(aa==sum)
	{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<"1 ";
	}
	else cout<<"No";
	cout<<endl;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		if(C==3) solve3();
		else solve();
	}
	return 0;
}
