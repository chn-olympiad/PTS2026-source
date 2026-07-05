#include<bits/stdc++.h>
using namespace std;
int ID,T,n,k;
string s,a;
int ck(int len,int x)
{
	a=' ';
	for(int i=1;i<=len;i++)
		if(x&(1<<(i-1)))
			a.push_back('1');
		else
			a.push_back('0');
//	if(len==4&&x==10)
//		cout<<s<<" "<<len<<" "<<x<<" "<<a<<"\n";
	int bx=0;
	for(int i=1;i+n-1<=len;i++)
	{
		string sub="";
		for(int j=i;j<=i+n-1;j++)
			sub.push_back(a[j]);
//		if(len==4&&x==10)
//			cout<<i<<" "<<i+n-1<<" "<<sub<<"\n";
		if(sub==s)
		{
			bx=1;
			break;
		}
	}
	if(!bx)
	{
//		if(len==4&&x==10)
//			cout<<"Out1\n"; 
		return 0;
	}
	int cnt=0;
	for(int i=1;i<=len;i++)
	{
		string sub="";
		for(int j=i;j<=len;j++)
		{
			sub.push_back(a[j]);
//			if(len==4&&x==10)
//				cout<<i<<" "<<j<<" "<<sub<<" "<<(sub<s)<<"\n";
			if(sub<s)
			{
				cnt++;
				if(cnt>k)
					return 0;
			}
		}
	}
	return cnt==k;
}
void Main()
{
	cin>>n>>k>>s;
	if(ID<=3)
	{
		for(int i=s.size();i<=15;i++)
			for(int j=0;j<(1<<i);j++)
				if(ck(i,j))
				{
					for(int k=1;k<=i;k++)
						if(j&(1<<(k-1)))
							cout<<1;
						else
							cout<<0;
					cout<<"\n";
					return;
				}
		cout<<"Impossible\n";
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>ID>>T;
	while(T--)Main();
	return 0;
}
