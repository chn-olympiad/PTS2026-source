#include<bits/stdc++.h>
using namespace std;
int rd()
{
	int x=0,y=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')y=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1)+(x<<3)+(ch^48);
	return x*y;
}
int ct,t,n,kt,a[300],b[300],c[300];
char s[300];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ct=rd();t=rd();
	while(t--)
	{
		n=rd();kt=rd();
		scanf("%s",s+1);
		for(int i=1;i<=n;i++)c[i]=s[i]-'0';
		bool res=0;
		for(int i=1;i<=15;i++)
		{
			for(int j=0;j<(1<<i);++j)
			{
				int fcnt=0;bool ck=0;
				for(int k=1;k<=i;++k)a[k]=(j>>k-1)&1;
				for(int l=1;l<=i;++l)
				{
					int cnt=0;
					for(int r=l;r<=i;++r)
					{
						b[++cnt]=a[r];
						if(b[cnt]>c[cnt])break;
						else if(b[cnt]<c[cnt])
						{
							fcnt+=(i-r+1);
							break;
						}
						else 
						{
							if(cnt==n){ck=1;break;}
							fcnt++;
						}
					}
				}
				if(ck&&fcnt==kt)
				{
					res=1;
					for(int k=1;k<=i;++k)printf("%d",a[k]);puts("");
					break;
				}
			}
			if(res)break;
		}
		if(!res)puts("Impossible");
	}

	return 0;
}

