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
const int MAXN=256;
const int N=250;
const int INF=0x3f3f3f3f;
const long long LINF=0x3f3f3f3f3f3f3f3f;
int sid;
bool F[MAXN][MAXN][2];
basic_string <int> G[MAXN][MAXN][2];
inline void init(){
	F[2][0][1]=true;
	F[0][2][0]=true;
	G[2][0][1].push_back(1);
	G[0][2][0].push_back(2);
	for(int i=0;i<=N;i++)
	{
		for(int j=0;j<=N;j++)
		{
			if(F[i][j][0]){
				if(!F[i+1][j][1]){
					F[i+1][j][1]=true;
					G[i+1][j][1]=G[i][j][0];
					G[i+1][j][1]+=1;
				}
				for(int k=1;j+k<=N;k++)
				{
					if(!F[i][j+k][1]&&F[0][k][0]){
						F[i][j+k][1]=true;
						G[i][j+k][1]=G[i][j][0];
						G[i][j+k][1]+=G[0][k][0];
						G[i][j+k][1]+=1;
					}
				}
			}
			if(F[i][j][1]){
				if(!F[i][j+1][0]){
					F[i][j+1][0]=true;
					G[i][j+1][0]=G[i][j][1];
					G[i][j+1][0]+=2;
				}
				for(int k=1;i+k<=N;k++)
				{
					if(!F[i+k][j][0]&&F[0][k][0]){
						F[i+k][j][0]=true;
						G[i+k][j][0]=G[i][j][1];
						for(int x:G[0][k][0])
						{
							G[i+k][j][0]+=x^3;
						}
						G[i+k][j][0]+=2;
					}
				}
			}
		}
	}
	// for(int i=0;i<=10;i++)for(int j=0;j<=10;j++)
	// {
	// 	if(F[i][j][0]){
	// 		printf("L %d %d\n",i,j);
	// 		for(int x:G[i][j][0])printf("%d ",x);puts("");
	// 	}
	// 	if(F[i][j][1]){
	// 		printf("R %d %d\n",i,j);
	// 		for(int x:G[i][j][1])printf("%d ",x);puts("");
	// 	}
	// }
}
int n,m,k,p;
int a[MAXN],b[MAXN],c[MAXN],X[MAXN];
bool f[MAXN][MAXN],g[MAXN];
int h[MAXN][MAXN];
basic_string <int> ans;
inline void soll(int x,int v){
	memset(f[x],false,sizeof(bool)*(k+1));
	if(g[x]){
		f[x][x]=true;
	}
	for(int i=1;i<=k;i++)if(f[x-1][i-1])
	{
		if(i<=p){
			for(int j=i;j<=p;j++)if((X[j]^X[i-1])==v)
			{
				if(F[0][j-i+1][1]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
			for(int j=p+1;j<=k;j++)if((X[j]^X[i-1])==v)
			{
				if(F[j-p][p-i+1][1]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
		}
		else{
			for(int j=i;j<=k;j++)if((X[j]^X[i-1])==v)
			{
				if(F[0][j-i+1][0]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
		}
	}
	// printf("%d %d\n",x,v);
	// for(int i=1;i<=k;i++)if(f[x][i]){
	// 	printf("%d ",i);
	// }puts("");
}
inline void solr(int x,int v){
	memset(f[x],false,sizeof(bool)*(k+1));
	if(g[x]){
		f[x][x]=true;
	}
	for(int i=1;i<=k;i++)if(f[x-1][i-1])
	{
		if(i<=p){
			for(int j=i;j<=p;j++)if((X[j]^X[i-1])==v)
			{
				if(F[0][j-i+1][0]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
			for(int j=p+1;j<=k;j++)if((X[j]^X[i-1])==v)
			{
				if(F[j-p][p-i+1][0]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
		}
		else{
			for(int j=i;j<=k;j++)if((X[j]^X[i-1])==v)
			{
				if(F[0][j-i+1][1]){
					f[x][j]=true;
					h[x][j]=i;
				}
			}
		}
	}
}
int cur;
inline void sol(int x,int y){
	basic_string <int> l,r;
	int L=0,R=0;bool C=0;
	while(!g[x])
	{
		int pos=h[x][y];
		if(pos<=p&&p<y){
			L=y-p;
			R=p-pos+1;
			if(x<=cur){
				C=1;
			}
			else{
				C=0;
			}
		}
		else{
			if(p<y){
				r.push_back((y-pos+1)<<1|(x<=cur));
			}
			else{
				l.push_back((y-pos+1)<<1|(x<=cur));
			}
		}
		x--;
		y=pos-1;
	}
	ans.clear();
	reverse(r.begin(),r.end());
	if(!L){
		for(int x:r)
		{
			bool now=x&1;
			x>>=1;
			ans+=G[x][0][now];
			ans.pop_back();
		}
		for(int x:r)
		{
			bool now=x&1;
			ans+=now?1:2;
		}
		for(int x:l)
		{
			bool now=x&1;
			x>>=1;
			ans+=G[0][x][now];
			ans.pop_back();
		}
		for(int x:l)
		{
			bool now=x&1;
			ans+=now?1:2;
		}
	}
	else{
		if(G[L][R][C].back()==2){
			ans=G[L][R][C];
			ans.pop_back();
			for(int x:r)
			{
				bool now=x&1;
				x>>=1;
				ans+=G[x][0][now];
				ans.pop_back();
			}
			for(int x:r)
			{
				ans+=2;
			}
			ans+=2;
			for(int x:l)
			{
				bool now=x&1;
				x>>=1;
				ans+=G[0][x][now];
				ans.pop_back();
			}
			for(int x:l)
			{
				ans+=1;
			}
		}
		else{
			ans=G[L][R][C];
			ans.pop_back();
			for(int x:l)
			{
				bool now=x&1;
				x>>=1;
				ans+=G[0][x][now];
				ans.pop_back();
			}
			for(int x:l)
			{
				ans+=1;
			}
			ans+=1;
			for(int x:r)
			{
				bool now=x&1;
				x>>=1;
				ans+=G[x][0][now];
				ans.pop_back();
			}
			for(int x:r)
			{
				ans+=2;
			}
		}
	}
	// for(int x:l)printf("%d ",x);puts("");
	// for(int x:r)printf("%d ",x);puts("");
	for(int x:ans)
	{
		printf("%d ",x);
	}
	putchar('\n');
}
inline bool sol_spc(int p=0,int q=0){
	if(!p&&!q){
		a[0]=a[n];
		b[0]=b[m];
		a[n+1]=a[1];
		b[m+1]=b[1];
		for(int i=1;i<=n;i++)
		{
			if(a[i-1]&1&&a[i]&1&&a[i+1]&1){
				p=i;
			}
		}
		for(int i=1;i<=m;i++)
		{
			if(b[i-1]&1&&b[i]&1&&b[i+1]&1){
				q=i;
			}
		}
	}
	k=0;
	for(int i=p+1;i<=n;i++)
	{
		c[++k]=a[i];
	}
	::p=k;
	for(int i=1;i<p;i++)
	{
		c[++k]=a[i];
	}
	for(int i=1;i<=k;i++)
	{
		X[i]=X[i-1]^c[i];
	}
	p=1;
	int cnt=0;
	f[0][0]=true;
	memset(g,false,sizeof(bool)*(k+1));
	g[0]=true;
	for(int i=q+1;i<=m;i++)
	{
		cnt++;
		if(p&&c[cnt]==b[i]){
			g[cnt]=true;
			p++;
		}
		else{
			p=0;
		}
		soll(cnt,b[i]);
	}
	cur=cnt;
	basic_string <int> val;
	for(int i=1;i<q;i++)
	{
		cnt++;
		solr(cnt,b[i]);
		val+=b[i];
	}
	for(int i=cnt;i>=cur;i--)
	{
		int pos=k-(cnt-i);
		if(f[i][pos]){
			puts("Yes");
			sol(i,pos);
			return true;
		}
		if(val.back()!=c[pos]){
			break;
		}
		val.pop_back();
	}
	return false;
}
inline void solve(){
	scanf("%d%d",&n,&m);
	int A=0,B=0;
	for(int i=1;i<=n;i++)
	{
		scanf("%d",&a[i]);
		A^=a[i];
	}
	for(int i=1;i<=m;i++)
	{
		scanf("%d",&b[i]);
		B^=b[i];
	}
	if(n==m){
		for(int i=1;i<=n;i++)
		{
			if(a[i]^b[i]){
				puts("No");
				return ;
			}
		}
		puts("Yes");
		putchar('\n');
		return ;
	}
	if(A!=B){
		puts("No");
		return ;
	}
	if(m==1){
		puts("Yes");
		for(int i=1;i<n;i++)
		{
			printf("1 ");
		}
		putchar('\n');
		return ;
	}
	if(7<=sid&&sid<=16){
		if(!sol_spc()){
			puts("No");
		}
		return ;
	}
	if(17<=sid&&sid<=21){
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=m;j++)
			{
				if(sol_spc(i,j)){
					return ;
				}
			}
		}
		puts("No");
		return ;
	}
	puts("No");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	#ifdef LOCAL
	atexit([]{fprintf(stderr,"%.3lfs\n",(double)clock()/CLOCKS_PER_SEC);});
	#endif
	init();
	int t;
	scanf("%d%d",&sid,&t);
	while(t--)
	{
		solve();
	}
	return 0;
}