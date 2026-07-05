#include <bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255];
int qe[255];
int uo[1005];
int opp=0;
void dfs(int x,int y)
{
	if(y>x)
	{
		for(int i=1;i<=n;i++)
		{
			uo[i+n]=a[i];
		}
		int l=n+1,r=2*n;
		for(int i=1;i<=x;i++)
		{
			if(qe[i]==1)
			{
				r++;
				uo[r]=uo[l]^uo[l+1];
				l+=2;
			}
			else
			{
				l--;
				uo[l]=uo[r]^uo[r-1];
				r-=2;
			}
		}
		opp=1;
		for(int i=l;i<=r;i++)
		{
			if(b[i-l+1]!=uo[i])
			{
				opp=0;
				break;
			}
		}
		return;
	}
	qe[y]=1;
	dfs(x,y+1);
	if(opp)	return;
	qe[y]=2;
	dfs(x,y+1);
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int asdfjkl,lkjfdsa;
	cin>>lkjfdsa;
	cin>>asdfjkl;
	while(asdfjkl--)
	{
		cin>>n>>m;
		int werjkl=0,jklop=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			werjkl^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			jklop^=b[i];
		}
		if(m==1)
		{
			if(werjkl==b[1])
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
				{
					cout<<1<<" ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
			continue;
		}
		if(werjkl!=jklop)
		{
			cout<<"No"<<endl;
			continue;
		}
		if(m>n)
		{
			cout<<"No"<<endl;
			continue;
		}
		dfs(n-m,1);
		if(opp==0)
		{
			cout<<"No"<<endl;
			continue;
		}
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)
		{
			cout<<qe[i]<<" ";
		}
		opp=0;
		cout<<endl;
	}
	return 0;
}

