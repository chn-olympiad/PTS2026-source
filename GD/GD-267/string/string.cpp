#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,len,f[3005];
char s[205],tt[100005],ans[100005];
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=0;
	while('0'>ch||'9'<ch)
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	x*=w;
}
bool dfs(long long o){
	
	long long sum=0;
	for(int i=1;i<=o-1;i++)
	{
		bool bz=0; 
		for(int j=i;j<=o-1;j++)
		{
			if(bz) sum++;
			else
			{
				if(s[j-i+1]>tt[j]) bz=1;
				if(s[j-i+1]<tt[j]) break;
				if(j-i+1>=n&&!bz) break;
				sum++;
			}
		}
	}
	bool vis=0;
	for(int i=1;i<=o-1-n+1;i++)
	{
		bool bz=1;
		for(int j=i;j<=i+n-1;j++) if(tt[j]!=s[j-i+1]) bz=0;
		vis|=bz;
	}
	if(sum==k&&vis)
	{
		if(o-1<len)
		{
			for(int i=1;i<=o-1;i++) ans[i]=tt[i];
			len=o-1;
		}
		return 1;
	}
	if(o>15) return 0;
	bool bz=0;
	tt[o]='0';
	bz|=dfs(o+1);
	tt[o]='1';
	bz|=dfs(o+1);
	return bz;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c);read(t);
	while(t--)
	{
		read(n);read(k);
		scanf("%s",s+1);
		bool bz=1;
		for(int i=1;i<=n;i++) if(s[i]!='0') bz=0;
		if(bz)
		{
			len=0;
			if((n-1)*n/2+(n-1)>k||n==1){printf("Impossible\n");continue;}
			for(int i=1;i<=k;i++)
			{
				f[i]=1e18;
				for(int j=1;j<=k;j++)
				{
					if(min(n-1,j*1ll)*(min(n-1,j*1ll)+1)/2+max(0ll,j-n+1)*(n-1)<=i)
					{
						f[i]=min(f[i-(min(n-1,j*1ll)*(min(n-1,j*1ll)+1)/2+max(0ll,j-n+1)*(n-1))]+j+1,f[i]);
					}
				}
			}
			long long o=k;
			while(o!=0)
			{
				for(int j=1;j<=k;j++)
				{
					if(min(n-1,j*1ll)*(min(n-1,j*1ll)+1)/2+max(0ll,j-n+1)*(n-1)<=o)
					{
						if(f[o-(min(n-1,j*1ll)*(min(n-1,j*1ll)+1)/2+max(0ll,j-n+1)*(n-1))]+j+1==f[o])
						{
							for(int i=len+1;i<=len+j;i++) tt[i]='0';
							tt[len+j+1]='1';
							len+=j+1;
							o=o-(min(n-1,j*1ll)*(min(n-1,j*1ll)+1)/2+max(0ll,j-n+1)*(n-1));
							break;
						}
					}
				}
			}
			len--;
			for(int i=1;i<=len;i++) putchar(tt[i]);
			putchar('\n');
		}
		else
		{
			len=1e18;
			if(!dfs(1))printf("Impossible\n");
			else
			{
				for(int i=1;i<=len;i++) putchar(ans[i]);
				putchar('\n');
			}
		}
	}
	
	return 0;
}
