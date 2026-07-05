#include<bits/stdc++.h>
using namespace std;
int cd,n,k;
char tt[20];
int zh[55];
string s;
int dfs(int p,int mb)
{
	if (p==mb)
	{
		int cz=0,wc=0;
		for (int i=0;i<mb;i++)
		{
			string zc="";
			for (int j=i;j<mb;j++)
			{
				zc=zc+tt[j];
				if (j-i+1==cd)
				{
					if (zc==s)
					{
						cz=1;
					}
				}
				if (zc<s)
				{
					wc=wc+1;
				}
			}
		}
		if (wc==k&&cz==1)
		{
			return 1;
		}
		return 0;
	}
	tt[p]='0';
	if (dfs(p+1,mb)>0) 
	{
		return 1;
	}
	tt[p]='1';
	if (dfs(p+1,mb)>0) 
	{
		return 1;
	}
	return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if (c<=3)
	{
		for (int i=1;i<=t;i++)
		{
			cin>>n>>k;
			cin>>s;
			cd=s.length();
			int q=0;
			for (int j=cd;j<=15;j++)
			{
				int w=dfs(0,j); 
				if (w==1)
				{
					for (int k=0;k<j;k++)
					{
						cout<<tt[k];
					}
					cout<<endl;
					q=1;
					break;
				}
			}
			if (q==0)
			{
				cout<<"Impossible"<<endl;
			} 
		}
	}
	else
	{
		if (c<=6)
		{
			zh[1]=1;
			for (int i=2;i<=50;i++)
			{
				zh[i]=zh[i-1]+i;
			}
			for (int i=1;i<=t;i++)
			{
				cin>>n>>k;
				cin>>s;
				if (k<zh[n-1]+(n-1))
				{
					cout<<"Impossible"<<endl;
				} 
				else
				{
					int ss=k-zh[n-1]-(n-1);
					for (int j=1;j<=n;j++)
					{
						cout<<0;
					}
					ss=ss/(n-1);
					for (int j=1;j<=n-1+ss;j++)
					{
						cout<<0;
					}
					k=k-zh[n-1];
					k=k%(n-1);
					for (int j=n-1;j>=1;j--)
					{
						while(k>=zh[j])
						{
							cout<<1;
							for (int l=1;l<=j;l++)
							{
								cout<<0;
							}
							k=k-zh[j];
						}
					}
					cout<<endl;
				}
			}
		}
	}
}
