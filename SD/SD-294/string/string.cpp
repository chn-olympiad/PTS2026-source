#include<bits/stdc++.h>
#define LOCAL
using namespace std;
const int N=2e5+10; 
int c,T;
int n,k;
int mn,slen;
char s[N],t[N],ans[N];
void dfs(int len)
{
	if(len>15)return ;
	if(len>mn)return ;
	int f=0;
	for(int l=1;l<=len;l++)
	{
		int r=l+slen-1;
		if(r>len)break;
		int fl=1;
		for(int i=l;i<=r;i++)
		{
			if(s[i-l+1]!=t[i])
			{
				fl=0;
			}
		}
		if(fl)
		{
			f=1;
			break;
		}
	}
	if(f)
	{
		int cnt=0;
		for(int l=1;l<=len;l++)
		{
			for(int r=l;r<=len;r++)
			{
				int fl=0;
				for(int i=l;i<=r;i++)
				{
					if(i-l+1>slen)break;
					if(t[i]>s[i-l+1])
					{
						fl=1;
						break;
					}
					if(t[i]<s[i-l+1])
					{
						fl=1;
						cnt++;
						break;
					}
				}
				if(!fl&&r-l+1<slen)cnt++;
			}
		}
		if(cnt==k)
		{
			if(len<mn)
			{
				mn=len;
				for(int i=1;i<=len;i++)
				{
					ans[i]=t[i];
				}
			}
		}
	}
	t[len+1]='0';
	dfs(len+1);
	t[len+1]='1';
	dfs(len+1);
}
int main()
{
	#ifdef LOCAL
		freopen("string.in","r",stdin);
		freopen("string.out","w",stdout);
	#endif
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		if(c>=1&&c<=3)
		{
			slen=n;
			mn=16;
			dfs(0);
			if(mn==16)
			{
				puts("Impossible");
			}
			else
			{
				for(int i=1;i<=mn;i++)
				{
					putchar(ans[i]);
				}
				puts("");
			}
		}
		if(c>=4&&c<=6)
		{
			if((2+n)*(n-1)/2>k)
			{
				puts("Impossible");
			}
			else
			{
				int tmp=k,tot=0;
				for(int i=5000;i>=1;i--)
				{
					int tp;
					if(i>=n)tp=(i+i-n+2)*(n-1)/2;
					else tp=(i+1)*i/2;
					for(int j=1;j<=tmp/tp;j++)
					{
						if(tot!=0)ans[++tot]='1';
						for(int p=1;p<=i;p++)
						{
							ans[++tot]='0';
						}
					}
					tmp%=tp;
				}
				if(!tmp)
				{
					for(int i=1;i<=tot;i++)
					{
						putchar(ans[i]);
					}
					puts("");
				}
				else
				{
					puts("Impossible");
				}
			}
		}
	}
	#ifdef LOCAL
		fclose(stdin);
		fclose(stdout);
	#endif
	return 0;
}
