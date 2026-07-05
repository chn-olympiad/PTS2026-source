#include<set>
#include<map>
#include<ctime>
#include<cmath>
#include<queue>
#include<stack>
#include<vector>
#include<string>
#include<cstdio>
#include<bitset>
#include<cstring>
#include<cstdlib>
#include<numeric>
#include<iostream>
#include<algorithm>
using namespace std;
const int MAXN=1e5+10;
const int N=1e5;
const int INF=0x3f3f3f3f;
const long long LINF=0x3f3f3f3f3f3f3f3f;
int n,k,ans=INF;
char s[MAXN],t[MAXN],a[MAXN];
inline void chk(int c){
	if(ans<=c){
		return ;
	}
	int cnt=0;
	for(int i=1;i<=c;i++)
	{
		int x=0;
		for(int j=i;j<=c;j++)
		{
			if(!x){
				if(s[j-i+1]!=t[j]){
					x=t[j]<s[j-i+1]?1:-1;
				}
			}
			cnt+=x>0;
		}
	}
	if(cnt==k){
		ans=c;
		memcpy(a,t,sizeof(char)*(c+1));
		a[c+1]='\0';
	}
}
inline void solve(){
	scanf("%d%d",&n,&k);
	for(int i=0;i<=n+100;i++)
	{
		s[i]=0;
	}
	scanf("%s",s+1);
	ans=INF;
	for(int i=0;i<=7;i++)
	{
		for(int j=0;j<=7;j++)
		{
			for(int x=0;x<(1<<i);x++)
			{
				for(int y=0;y<(1<<i);y++)
				{
					int c=0;
					for(int k=0;k<i;k++)
					{
						t[++c]=(bool)(x&1<<k)+'0';
					}
					for(int k=1;k<=n;k++)
					{
						t[++c]=s[k];
					}
					for(int k=0;k<j;k++)
					{
						t[++c]=(bool)(y&1<<k)+'0';
					}
					chk(c);
				}
			}
		}
	}
	if(ans==INF){
		puts("Impossible");
	}
	else{
		printf("%s\n",a+1);
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	#ifdef LOCAL
	atexit([]{fprintf(stderr,"%.3lfs\n",(double)clock()/CLOCKS_PER_SEC);});
	#endif
	int t;
	scanf("%*d%d",&t);
	while(t--)
	{
		solve();
	}
	return 0;
}