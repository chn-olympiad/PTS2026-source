#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
const int N=57;
string a;
int ok;
char ans[N];
char num[N];
void dfs(int x,int mb)
{
	if(ok)
	return;
	if(x==mb+1)
	{
		int op=0,cnt=0;
		for(int i=1;i<=mb;i++)
		{
			string s;
			for(int j=i;j<=mb;j++)
			{
				s+=num[j];
				if(s==a)
				op=1;
				if(s<a)
				cnt++;
			}
			
		}
		if(cnt==k&&op)
		{
			for(int i=1;i<=mb;i++)
			ans[i]=num[i];
			ok=1;
		}
		return ;
	}
	num[x]='0';
	dfs(x+1,mb);
	num[x]='1';
	dfs(x+1,mb);
}
int main()
{
	freopen("string.in","r",stdin);
freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k;
		cin>>a;
		ok=0;
		if(c<=3)
		{
			for(int i=1;i<=15;i++)
			{
				dfs(1,i);
				if(ok)
				{
					for(int j=1;j<=i;j++)
					cout<<ans[j];
					cout<<endl;
					break;
				}
			}
			if(!ok)
			cout<<"Impossible"<<endl;
		}
		if(c>3&&c<=6)
		{
			int cnt=n*(n+1)/2-1;
			if(cnt>k)
			{
				cout<<"Impossible"<<endl;
			}
			else
			{
				string res;
				res+=a;
				int now=n;
				while(cnt<k)
				{
					int xx=0;
					if(now>=n-2)
					xx=n-1;
					else
					xx=now+1;
					if(cnt+xx<=k)
					{
						cnt+=xx;
						res+='0';
						now++;
					}
					else
					{
						res+='1';
						now=0;
					}
					//cout<<xx<<' ';
					
				}
				cout<<res<<endl;
			}
		}
	}
	return 0;
}




