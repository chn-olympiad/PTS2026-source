#include <bits/stdc++.h>
using namespace std;
const int siz=1e5+10;
string s,t;
int n,m=0,k;
bool pd()
{
	int ok=0,cn=0;
	for(int i=1;i+n-1<=m;i++)
		if(t.substr(i,n)==s)ok=1;
	if(!ok)return 0;
//	cerr<<t<<'\n';
	for(int i=1;i<=m;i++)
		for(int j=i;j<=m;j++)
			if(t.substr(i,j-i+1)<s)cn++;
			else break;
	return cn==k;
}
int w(int x){return (x<n?x*(x+1)/2:x*(x+1)/2-(x-n+2)*(x-n+1)/2);}
int co(int x)
{
	int ans=0;
	for(int i=x;i>=1;i--)
		while(x>=w(i))
			x-=w(i),ans+=i+1;
	return ans;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,q;
	cin>>c>>q;
	while(q--)
	{
		cin>>n>>k>>s;
		if(c<=3)
		{
			int shu=0;
			for(int le=n;le<=15&&!shu;le++)
				for(int i=0;i<(1<<le);i++)
				{
					m=le;t="#";
					for(int j=1;j<=le;j++)t+='0'+((i>>(j-1))&1);
					if(pd())
					{
						for(int i=1;i<=m;i++)
							cout<<t[i],shu=1;
						cout<<'\n';
						break;
					}
				}
			if(!shu)cout<<"Impossible\n";
		}
		else if(c<=6)
		{
			if(n*(n+1)/2-1>k||n==1)cout<<"Impossible\n";
			else
			{
			cout<<s,k-=n*(n+1)/2-1;
			int o=k,de=0,mn=2e9,cn=0;
			while(o>=0)
			{
				if(mn>co(o)+cn)mn=co(o)+cn,de=o;
				o-=n-1,cn++;
			}
			while(k!=de)cout<<'0',k-=n-1;
			for(int i=k;i>=1;i--)
				while(k>=w(i))
				{
					cout<<'1';
					for(int j=1;j<=i;j++)cout<<'0';
					k-=w(i);
				}
			cout<<'\n';
			}
		}
	}
	return 0;
}