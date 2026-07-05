#include<cstdio>
#include<algorithm>
using namespace std;
const int N=203,M=2e5+5;
int C,T,n,k,ans[M],qz[N],a[M];
char s[N],t[M];
bool pd(int st,int ed)
{
	int mn=min(ed-st+1,n);
	for(int i=1;i<=mn;i++)
	{
		if(s[i]<t[st+i-1]) return 0;
		if(s[i]>t[st+i-1]) return 1;
	}
	if(n>ed-st+1) return 1;
	return 0;
}
int chk(int l)
{
	int tot=k;
	for(int i=1;i<=l;i++)
	{
		for(int j=i;j<=l;j++)
		{
			if(pd(i,j)) tot--;
		}
	}
	return tot;
}
bool fnd(int l)
{
	for(int i=1;i<=l-n+1;i++)
	{
		bool flg=0;
		for(int j=1;j<=n;j++)
		{
			if(s[j]!=t[j+i-1])
			{
				flg=1;
				break;
			}
		}
		if(!flg) return 1;
	}
	return 0;
}
bool dfs(int x)
{
	for(int i=0;i<(1<<x);i++)
	{
		for(int j=1;j<=x;j++)
			t[j]=((i>>(j-1))&1)+48;
		if(!fnd(x)) continue;
		if(chk(x)==0)
		{
			for(int j=1;j<=x;j++)
				printf("%c",t[j]);
			printf("\n");
			return 1;
		}
	}
	return 0;
}
void dfs0()
{
	int ln=n,minn=1e9,tmp=0;
//	int num=n;
	if(k%(n-1)==0)
	{
		for(int i=1;i<=ln;i++)
			printf("%c",t[i]);
		for(int i=1;i<=k/(n-1);i++)
			printf("0");
		printf("\n");
		return;
	}
	while(k>=n-1)
	{
		int nw=k,sum=0;
		for(int i=n-1;i>=1;i--)
		{
			a[i]=nw/qz[i];
			sum+=a[i];
			nw=nw-nw/qz[i]*qz[i];
		}
		if(sum<minn)
		{
			minn=sum;
			for(int i=1;i<n;i++)
				ans[i]=a[i];
			tmp=ln;
		}
		k-=(n-1);
		t[++ln]='0';
	}
	for(int i=1;i<=tmp;i++)
		printf("%c",t[i]);
	for(int i=1;i<n;i++)
	{
		for(int j=1;j<=ans[i];j++)
		{
			printf("1");
			for(int p=1;p<=i;p++)
				printf("0");
		}
	}
	printf("\n");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--)
	{
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		for(int i=1;i<=n;i++)
			t[i]=s[i],qz[i]=qz[i-1]+i;
		int tmp=chk(n);
		if(tmp<0)
		{
			printf("Impossible\n");
			continue;
		}
		if(tmp==0)
		{
			for(int i=1;i<=n;i++)
				printf("%c",s[i]);
			printf("\n");
			continue;
		}
		if(n<=15&&k<=200)
		{
			bool flg=0;
			for(int i=n+1;i<=15;i++)
			{
				if(dfs(i))
				{
					flg=1;
					break;
				}
			}
			if(!flg) printf("Impossible\n");
//			else printf("   %d\n",chk(2));
			continue;
		}
		bool flg0=0;
		for(int i=1;i<=n;i++)
		{
			if(s[i]=='1') flg0=1;
		}
		if(!flg0)
		{
			k=tmp;
			dfs0();
			continue;
		}
	}
	return 0;
}
