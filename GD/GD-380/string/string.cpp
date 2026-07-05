#include<iostream>
#include<cstdio>
#define int long long
using namespace std;
int n,K,Min,v[100];
string s,Min1;
void hs(int q)
{
	if(q>n)
	{
		for(int i=1;i<=q-n;i++)
		{
			for(int j=1;j<=n;j++)
				if(v[j+i-1]!=s[j])
					goto gg;
			goto ggg;
			gg:;			
		}
		goto gggg;
		ggg:;
		int t=0;
		for(int i=1;i<q;i++)
		{
			int f=0;
			for(int j=i;j<q;j++)
			{
				if(f==0&&v[j]<s[j-i+1])
					f=1;
				if(f==0&&(j-i+1==n||v[j]>s[j-i+1]))
					break;
				t++;
			}	
		}
		if(t==K&&q<Min)
		{
			Min=q;
			Min1="";
			for(int i=1;i<q;i++)
				Min1+=v[i];
		}
	}
	gggg:;
	if(q==16)
		return;
	v[q]='0';
	hs(q+1);
	v[q]='1';
	hs(q+1);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T,sb;
	cin>>sb>>T;
	while(T--)
	{
		cin>>n>>K>>s;
		s=" "+s;
		Min=2e18;
		hs(1);
		if(Min==2e18)
			cout<<"Impossible\n";
		else
			cout<<Min1<<'\n';
	}
	return 0;
}

