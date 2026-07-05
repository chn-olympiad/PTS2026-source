#include <bits/stdc++.h>
#define pb push_back
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef long double ldb;
using namespace std;

const int N=205;
int n,K,testid,T;
int f[N][N];
char c[N];

int geti(int x,int i)
{
	return (x>>i-1)&1;
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	scanf("%d%d",&testid,&T);
	if(testid<=3)
	{
		while(T--)
		{
			scanf("%d%d",&n,&K);
			scanf("%s",c+1);
			int cnum=0;
			for(int i=1;i<=n;i++)
				cnum=cnum*2+c[i]-'0';
			
			int ansflag=0;
			for(int m=n;m<=15;m++)
			{
				for(int s=0;s<1<<m;s++)
				{
					
					int flag=0;
					for(int l=1;l<=m;l++)
					{
						int r=l+n-1,now=0;
						for(int i=l;i<=r;i++)
							now=now*2+geti(s,i);
						if(now==cnum) 
						{
							flag=1;
							break;
						}
					}
					if(!flag) continue;
					
					int cnt=0;
					for(int l=1;l<=m;l++)
					{
						int now=0,len=0;
						for(int r=l;r<=m;r++)
						{
							len++;
							now=now*2+geti(s,r);
							int now2=now;
							if(len<n) now2<<=n-len;
							if(n<len) now2>>=len-n;
							if(len<n)
							{
								if(now2<=cnum) cnt++;
							}
							else
							{
								if(now2<cnum) cnt++;
							}
						}
					}
					if(cnt==K) 
					{
						for(int i=1;i<=m;i++) 
							printf("%d",geti(s,i));
						puts("");
						ansflag=1;
						goto here;
					}
				}
			}
			here:
			if(!ansflag) puts("Impossible");
		}
		return 0;
	}
	
	
	
	
	
	
	
}

