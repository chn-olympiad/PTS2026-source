#include <bits/stdc++.h>
using namespace std;
int n,k;
int f[7005];
int g[7005];
string s;
int uoo(int x)
{
	if(x<n)
	{
		return x*(x+1)/2;
	}
	else
	{
		return (n-1)*(x*2-n+2)/2;
	}
}
int qe[20];
int opp=0;
int check(int x,int y)
{
	for(int i=x;i<=min(x+n,y);i++)
	{
		int uio=s[i-x]-'0';
		if(qe[i]<uio)
		{
			return 1;
		}
		if(qe[i]>uio)
		{
			return 0;
		}
	}
	if(y-x+1>=n)
	{
		return 0;
	}
	return 1;
}
void dfs(int x,int y)
{
	if(y>x)
	{
		int flag=0;
		for(int i=1;i<=x-n+1;i++)
		{
			int fflag=1;
			for(int j=0;j<n;j++)
			{
				if((s[j]-'0')!=qe[i+j])
				{
					fflag=0;
					break;
				}
			}
			if(fflag==1)
			{
				flag=1;
				break;
			}
		}
		if(flag==0)	return;
		int cnt=0;
		for(int i=1;i<=x;i++)
		{
			for(int j=i;j<=x;j++)
			{
				if(check(i,j)){	
					cnt++;
				}
			}
		}
		if(cnt==k)
		{
			opp=1;
		}
		return;
	}
	qe[y]=0;
	dfs(x,y+1);
	if(opp)	return;
	qe[y]=1;
	dfs(x,y+1);
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int asdfjkl,lkjfdsa;
	for(int i=1;i<=7000;i++)
	{
		f[i]=0x3f3f3f3f;
	}
	cin>>lkjfdsa;
	cin>>asdfjkl;
	while(asdfjkl--)
	{
		cin>>n>>k;
		cin>>s;
		int flag1=1,flag2=1;
		for(int i=0;i<n;i++)
		{
			if(s[i]=='1')
			{
				flag1=0;
			}
			else
			{
				flag2=0;
			}
		}
		if(s=="0")
		{
			cout<<"Impossible"<<endl;
			continue;
		}
		if(flag1)
		{
			if(n*(n+1)/2>k)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=k;i++)
			{
				for(int j=1;uoo(j)<=i;j++)
				{
					int cntt=f[i-uoo(j)]+j+1;
					if(i-uoo(j)==0)
					{
						cntt--;
					}
					if(cntt<f[i])
					{
						g[i]=j;
						f[i]=cntt; 
					}
				}
			}
			int uo=k;
			while(uo)
			{
				for(int i=1;i<=g[uo];i++)
				{
					cout<<0;
				}
				uo-=uoo(g[uo]);
				if(uo!=0)
				{
					cout<<1; 
				}
			}
			cout<<endl;
			for(int i=1;i<=k;i++)
			{
				f[i]=0x3f3f3f3f;
				g[i]=0;
			}
			continue;
		}
		if(lkjfdsa==0||lkjfdsa==1||lkjfdsa==2||lkjfdsa==3)
		{
			for(int i=n;i<=15;i++)
			{
				dfs(i,1);
				if(opp)	
				{
					opp=i;
					break;	
				}
			}
			if(opp==0)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=opp;i++)
			{
				cout<<qe[i];
			}
			cout<<endl;
			opp=0;
			continue;
		}
	}
	return 0;
}
