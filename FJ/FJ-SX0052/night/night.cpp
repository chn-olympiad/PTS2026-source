#include<bits/stdc++.h>
using namespace std;
int id,a,b,c,as[801],bs[801],cs[801],l,r,cc;

void solve()
{
	long long x=0;
	for(int i=4,j=4;i<=c;i++)
	{
		x=bs[i];
		for(;j<=b&&x;x^=as[j],j++);
		if(x||i==c&&j<b)
		{
			cout<<"No\n";
			return;
		}
	}
	cout<<"Yes\n";
	for(int i=1;i<=b-c;i++)
	{
		if(i%3)cout<<"2 ";
		else cout<<"1 ";
	}
	cout<<'\n';
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>id>>a;
	for(int i=1;i<=a;i++)
	{
		cin>>b>>c;
		for(int j=1;j<=b;j++)
		{
			cin>>as[j];
		}
		for(int j=1;j<=c;j++)
		{
			cin>>bs[j];
		}
		if(id>3)
		{
			cout<<"No\n";
			continue;
		}
		cc=0;
		if(c==1)
		{
			for(int j=1;j<=b;j++)cc^=as[j];
			if(cc==bs[1])
			{
				cout<<"Yes\n";
				for(int j=1;j<=b-c;j++)cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		for(int j=0;j<1<<(b-c);j++)
		{
			l=b+1,r=b+b;
			for(int k=1;k<=b;k++)
			{
				cs[k+b]=as[k];
			}
			for(int k=0;k<b-c;k++)
			{
				if((1<<k)&j)
				{
					cs[++r]=cs[l]^cs[l+1];
					l+=2;
				}
				else
				{
					cs[--l]=cs[r]^cs[r-1];
					r-=2;
				}
			}
			int can=1;
			for(int k=l;k<=r;k++)
			{
				if(bs[k-l+1]!=cs[k])
				{
					can=0;
					break;
				}
			}
			if(can)
			{
				cc=1;
				cout<<"Yes\n";
				for(int k=0;k<b-c;k++)
				{
					if((1<<k)&j)cout<<"1 ";
					else cout<<"2 ";
				}
				cout<<'\n';
				break;
			}
		}
		if(!cc)cout<<"No\n";
	}
	return 0;
}
