#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
typedef unsigned long long ull;
typedef long long ll;
const ull N=20;
ull c,T;
ull n,m;
ull a[N],b[N];
ull t[N<<2];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%llu%llu",&c,&T);
	while(T--)
	{
		scanf("%llu%llu",&n,&m);
		for(ull i(1);i<=n;++i) scanf("%llu",&a[i]);
		for(ull i(1);i<=m;++i) scanf("%llu",&b[i]);
		if(n-m>40)
		{
			puts("No");
			continue;
		}
		bool ext=0;
		for(ull k(0);k<(1ull<<(n-m));++k)
		{
			ull hd=n,tl=n-1;
			for(ull i(1);i<=n;++i) t[++tl]=a[i];
			for(ull i(1);i<=n-m;++i)
			{
				ull tp=((k>>(i-1))&1);
				if(tp==0)
				{
					ull x=t[hd++],y=t[hd++];
					t[++tl]=x^y;
				}
				else
				{
					ull x=t[tl--],y=t[tl--];
					t[--hd]=x^y;
				}
			}
			bool flg=1;
			for(ull i(hd),j(1);i<=tl;++i,++j) if(t[i]!=b[j]) flg=0;
			if(flg)
			{
				ext=1;
				puts("Yes");
				for(ull i(1);i<=n-m;++i)
				{
					ull tp=((k>>(i-1))&1);
					printf("%llu ",tp+1);
				}
				puts("");
				break;
			}
		}
		if(!ext) puts("No");
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
