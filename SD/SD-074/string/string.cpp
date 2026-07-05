#include<iostream>
#include<cstdio>
#include<cstring>
#define calc(x) (x*(x+1)/2)
using namespace std;
const int N=5000;
const int inf=0x3f3f3f3f;
int n,m,s,l,testid,T,k,f[N],g[N];
char a[N],b[N];
inline int read()
{
	char x=getchar();
	int ans=0;
	while(x<'0'||x>'9')
		x=getchar();
	while(x>='0'&&x<='9')
	{
		ans=(ans<<1)+(ans<<3)+(x^48);
		x=getchar();
	}
	return ans;
}
int cmp(int l,int r)
{
	int len=r-l+1;
	for(int i=1;i<=min(len,n);i++)
	{
		int j=l+i-1;
		if(a[i]>b[j])
			return 1;
		if(a[i]<b[j])
			return 2;
	}
	if(len==n)
		return 0;
	if(n>len)
		return 1;
	return 2;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	testid=read(),T=read();
	for(;T;T--)
	{
		n=read(),k=read();
		scanf("%s",a+1);
		if(testid<=3)
		{
			bool flag=0;
			for(int m=n;m<=15;m++)
			{
				for(int S=0;S<(1<<m);S++)
				{
					for(int i=1;i<=m;i++)
						b[i]=((S>>(i-1))&1)+'0';
					int cnt[3]={0,0,0};
					for(int l=1;l<=m;l++)
						for(int r=l;r<=m;r++)
							cnt[cmp(l,r)]++;
					if(cnt[0]&&cnt[1]==k)
					{
						flag=1;
						for(int i=1;i<=m;i++)
							putchar(b[i]);
						puts("");
						break;
					}
				}
				if(flag)
					break;
			}
			if(!flag)
				puts("Impossible");
			continue;
		}
		if(testid<=6)
		{
			if(calc(n)-1>k)
			{
				puts("Impossible");
				continue;
			}
			memset(f,inf,sizeof(f));
			f[0]=0;
			for(int i=1;i<N;i++)
			{
				for(int j=1;j<n&&calc(j)<=i;j++)
				{
					if(f[i-calc(j)]+j+1<f[i])
					{
						f[i]=f[i-calc(j)]+j+1;
						g[i]=j;
					}
				}
//				cerr<<i<<" "<<f[i]<<endl;
			}
//			if(calc(n)==k)
//			{
//				for(int i=1;i<=n;i++)
//					putchar('0');
//				puts("");
//				continue;
//			}
			k-=calc(n)-1;
			int ans=inf,id=0;
			for(int i=0;1;i++)
			{
//				cout<<i<<endl;
				if(i*(n-1)>k)
					break;
				if(ans>i+f[k-i*(n-1)])
				{
//					if(k-i*(n-1)==11)
//						cerr<<i<<" "<<f[k-i*(n-1)]<<endl;
//					if(k-i*(n-1)==5)
//						cerr<<i<<" "<<f[k-i*(n-1)]<<endl;
					ans=i+f[k-i*(n-1)];
					id=i;
				}
			}
//			cerr<<f[11]<<" "<<f[5]<<endl;
			for(int i=1;i<=n+id;i++)
				putchar('0');
			int x=k-id*(n-1);
//			cerr<<"X"<<x<<endl;
//			cerr<<calc(n)<<" "<<id*n<<endl;
			while(x)
			{
//				cout<<endl<<x<<" "<<g[x]<<endl;
				putchar('1');
				for(int i=1;i<=g[x];i++)
					putchar('0');
				x-=calc(g[x]);
			}
			puts("");
		}
	}
}
