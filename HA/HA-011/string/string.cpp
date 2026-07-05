#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define intt __int128
using namespace std;
int a[210],b[210];
char aa[210];
int n,len,k,ok=0;
void check()
{
	int okk=0,ok1=0;
	for(int i=1;i<=n;i++)
	{
		okk=0;
		for(int j=1;j<=len;j++)
		{
			if(j+i-1>n){okk=1;break;}
			if(b[j+i-1]!=a[j]){okk=1;break;}
		}
		if(okk==0){ok1=1;break;}
	}
	if(ok1==0) return;
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=len;j++)
		{
			if(j+i-1>n) break;
			if(b[j+i-1]<a[j]){ans+=n-j-i+1+1;break;}
			if(b[j+i-1]>a[j]) break;
			if(j!=len) ans++;
			if(b[j+i-1]==a[j]) continue;
		}
	}
	if(ans==k)
	{
		ok=1;
		for(int i=1;i<=n;i++)
		{
			cout<<b[i];
		}
		cout<<endl;
	}
}
void dfs(int now)
{
	if(ok==1) return;
	if(now==n+1&&ok==0)
	{
		check();
		return;
	}
	b[now]=0;
	dfs(now+1);
	b[now]=1;
	dfs(now+1);
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	srand(time(0));
	int C,t;
	cin>>C>>t;
	while(t--)
	{
		ok=0;
		cin>>len>>k;
		scanf("%s",aa+1);
		for(int i=1;i<=len;i++)
		{
			a[i]=aa[i]-'0';
		}
		if(len<=15) 
		{
			for(int i=len;ok==0;i++)
			{
				if(i-len>10) break;
				n=i;
				memset(b,0,sizeof(b));
				dfs(1);
			}
			if(ok==0) cout<<"Impossible"<<endl;
		}
		if(len>15)
		{
			for(int kkkk=len;kkkk<=len+400;kkkk++)
			{
				for(int i=1;i<=10000;i++)
				{
					for(int j=1;j<=kkkk;j++)
					{
						b[i]=rand()%2;
					}
					n=kkkk;
					check();
				}
			}
		}
	}
	return 0;
}

