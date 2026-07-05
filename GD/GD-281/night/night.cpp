#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,s1,s2,a[255],b[255],ky,s[755],c[255],cnt,ac[255],acnt;
void hi(int l,int r)
{
	if(ky)return ;
	if(r-l+1==m)
	{
		for(int i=1;i<=m;i++)
		{
			if(s[l+i-1]!=b[i])
			{
				break;
			}
			if(i==m)ky=1;
		}
		if(ky)
		{
			acnt=cnt;
			for(int i=1;i<=cnt;i++)
			{
				ac[i]=c[i];
			}
		}
		return ;
	}
	int yb=s[r+1];
	s[r+1]=s[l]^s[l+1];
	c[++cnt]=1;
	hi(l+2,r+1);
	s[r+1]=yb;
	yb=s[l-1];
	s[l-1]=s[r]^s[r-1];
	c[cnt]=2;
	hi(l-1,r-2);
	--cnt;
	s[l-1]=yb;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--)
	{
		ky=s1=s2=cnt=0;
		cin>>n>>m;
		for(int i=1;i<=3*n;i++)s[i]=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			s[i+n]=a[i];
			s1^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			s2^=b[i];
		}
		if(s1==s2)
		{
			cout<<"Yes\n";
			if(m==1)
			{
				if(s1==s2)
				{
					for(int i=1;i<=n-m;i++)
					{
						cout<<"1 ";
					}
					cout<<'\n';
				}
				else cout<<"No\n";
				continue;
			}
			hi(1+n,n+n);
			for(int i=1;i<=n-m;i++)
			{
				cout<<ac[i]<<' ';
			}
			cout<<'\n';
			continue;	
		}
		cout<<"No\n";
	}
	return 0;
}
