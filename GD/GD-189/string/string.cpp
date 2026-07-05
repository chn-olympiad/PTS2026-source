#include<bits/stdc++.h>
#define int long long 
using namespace std;

int c,T,n,k;
string s;

void out(int num,int len)
{
	for(int i=1;i<=len;i++)
		cout<<num;
}

char a[20],b[20],ans[20];
int mn;

int check(int x)
{
	int flag = -1;
	for(int i=0;i<min((long long)s.size(),x);i++)
	{
		if(a[i] < s[i])
		{
			flag = 1;
			break;
		}
		if(a[i] > s[i])
		{
			flag = 0;
			break;
		}
	}
	if(flag == -1)
	{
		if(x < (long long)s.size())
			flag = 1;
		else
			flag = 0;
	}
	return flag;
}

void dfs(int x)
{
	if(x>15 || x>=mn)
		return;
	
	if(x!=1)
	{
		int s = 0;
		for(int len=1;len<=x;len++)
		{
			for(int i=0;i<x-len+1;i++)
			{
				int j = i+len-1;
				int now = 0;
				for(int p=i;p<=j;p++)
					a[now++] = b[p];
				if(check(len) == 1)
					s++;
			}
		}
			
		if(s == k && x < mn)
		{
			mn = x;
			for(int i=0;i<x;i++)
				ans[i] = b[i];
		}
	} 
	
	b[x] = '0';
	dfs(x+1);
	b[x] = '1';
	dfs(x+1);
}

int cal_B(int n,int len)
{
	if(n <= len)
		return (n-1) * (len + len - (n-1) + 1) / 2;
	return (len+1)*len / 2;
}

void slove_B()
{
	if(cal_B(n,n) > k || n == 1)
	{
		cout<<"Impossible\n";
		return;
	}
	
	int f[3000],pre[3000],chose[3000],w[3000];
	memset(f,0x3f,sizeof(f));
	
	int x=0;
	 
	while(cal_B(n,x+1) <= k)
	{
		x++;
		w[x] = cal_B(n,x);
		if(x >= n)
		{
			f[w[x]] = 1;
			pre[w[x]] = 0;
			chose[w[x]] = x;
		}
	}
	
	for(int i=w[n]+1;i<=k;i++)
	{
		for(int j=1;j<=x;j++)
		{
			if( i-w[j] >= 0 )
			{
				if(f[i-w[j]] + 1 < f[i])
				{
					f[i] = f[i-w[j]] + 1 ;
					pre[i] = i-w[j];
					chose[i] = j;
				}
			}
		}
	}
	
	x = k;
	out(0,chose[x]);
	x = pre[x];
	while(x!=0)
	{
		out(1,1);
		out(0,chose[x]);
		x = pre[x];
	}
	cout<<"\n";
	return;
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k;
		cin>>s;
		
		int flagB = 1;
		for(int i=0;i < (long long)s.size();i++)
		{
			if(s[i] != '0')
				flagB = 0;
		}
		
		if(!flagB)
		{
			mn = 20;
			dfs(0);
			if(mn <= 15)
			{
				for(int i=0;i<mn;i++)
					cout<<ans[i];
				cout<<"\n";
			}
			else
				cout<<"Impossible\n";
		}
			
		if(flagB)
			slove_B();
	}
	
	return 0;
} 
