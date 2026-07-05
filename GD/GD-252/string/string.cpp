#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pb push_back
#define pii pair<int,int>
#define debug() cout<<"come here\n"
using namespace std;
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		f=(ch=='-'?-1:f);
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
void write(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar(x%10+'0');
	return ;
}
void writech(int x,char ch)
{
	write(x);
	putchar(ch);
}
int ch[20],ch2[20];
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),T=read();
	while(T--)
	{
		int n=read(),k=read();
		string s;
		cin>>s;
		s=' '+s;
		if(n>15)
		{
			puts("Impossible");
			continue;
		}
		for(int i=1;i<=n;i++)
		{
			ch[i]=s[i]-'0';
		}
		bool xd=1;
		for(int len=n;len<=15;len++)
		{
			if(!xd)break;
			for(int i=0;i<(1<<len);i++)
			{
				for(int j=1;j<=len;j++)
				{
					ch2[j]=(i>>(j-1))&1;
				}
				bool flag=0;
				for(int j=1;j<=len-n+1;j++)
				{
					bool now=1;
					for(int k=1;k<=n;k++)
					{
						if(ch2[j+k-1]!=ch[k])
						{
							now=0;
							break;
						}
					}
					flag|=now;
				}
				if(flag==0)continue;
				int cnt=0;
				for(int j=1;j<=len;j++)
				{
					int now=2;
					for(int k=j;k<=len;k++)
					{
						if(k-j+1>n||ch[k-j+1]==ch2[k])now=now;
						else if(ch[k-j+1]>ch2[k])now=(now==2?1:now);
						else now=(now==2?0:now);
						if(now==2&&(k-j+1)<n)cnt++;
						if(now==1)cnt++;
					}
				}
				if(cnt==k)
				{
					xd=0;
					for(int j=1;j<=len;j++)
					{
						write(ch2[j]);
					}
					puts("");
					break;
				}
			}
		}
		if(xd)puts("Impossible");
	}
	return 0;
}

