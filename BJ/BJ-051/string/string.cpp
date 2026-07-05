#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		int n,K,i,j,k,l;
		cin>>n>>K;
		string s;
		cin>>s;
		if(c>=4&&c<=6)
		{
			int z=n*(n+1)/2-1,cnt=0;
			if(n>1)
			{
				while(z<K)
				{
					z+=n-1;
					cnt++;
				}
				if(z==K)
				{
					for(i=1;i<=cnt;i++)
						cout<<0;
					cout<<s;
				}
				else
					cout<<"Impossible";
			}
			else
				cout<<"Impossible";
			cout<<'\n';
			continue;
		}
		int f3=0;
		for(i=n;i<=15;i++)
		{
			int m=(1<<i);
			for(j=0;j<m;j++)
			{
				int f2=0;
				for(k=0;k<(i-n+1);k++)
				{
					int f=1;
					for(l=0;l<n;l++)
					{
						if((s[l]-'0')!=((j>>(k+l))&1))
							f=0;
						break;
					}
					if(f)
					{
						f2=1;
						break;
					}
				}
				if(!f2)
					continue;
				int cnt=0;
				for(k=0;k<i;k++)
				{
					string s2="";
					for(l=k;l<i;l++)
					{
						s2+=char(((j>>l)&1)+'0');
						if(s2<s)
							cnt++;
						else
							break;
					}
				}
				if(cnt==K)
				{
					for(k=0;k<i;k++)
						cout<<((j>>k)&1);
					cout<<'\n';
					f3=1;
					break;
				}
			}
			if(f3)
				break;
		}
		if(!f3)
			cout<<"Impossible"<<'\n';
	}
	return 0;
}
