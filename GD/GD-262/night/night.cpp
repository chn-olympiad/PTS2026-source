#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=260;
LL lim,n,m,a[N],b[N],c[N],bd[N],A[N],B[N];
void miku(LL ans)
{
	if(!ans) return printf("No\n"),void();
	printf("Yes\n");
	for(int i=1;i<=n-m;i++) printf("%d ",1);
	printf("\n");
}
void solve()
{
	scanf("%lld%lld",&n,&m); LL x=0;
	for(int i=1;i<=n;i++) scanf("%lld",a+i),x^=a[i],A[i]=A[i-1]^a[i];
	for(int i=1;i<=m;i++) scanf("%lld",b+i),x^=b[i],B[i]=B[i-1]^b[i];
	if(x==0) return miku(1);
	for(int l=1;l<=m;l++)
		for(int r=l;r<=m;r++)
		{
			int len=r-l+1; c[len+1]=-1;
			for(int i=l;i<=r;i++) c[i-l+1]=b[i];
			for(int i=2,j=0;i<=len;i++)
			{
				while(c[j+1]!=c[i]&&j) j=bd[j];
				bd[i]=(j+=(c[i]==c[j+1]));
			}
			for(int i=1,j=0;i<=n;i++)
			{
				while(j&&c[j+1]!=a[i]) j=bd[j];
				j+=(a[i]==c[j+1]);
				if(j==len)
					if(!(A[n]^A[i]^A[i-j]^B[m]^B[r]^B[l-1]))
						return miku(1);
			}
		}
	miku(0);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	LL T; scanf("%lld%lld",&lim,&T);
	while(T--) solve();
	return 0;
}

