#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<algorithm>
#define N 205
#define M 3005
#define int long long
#define ll long long
#define ul unsigned long long
#define db double
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define rf(i,r,l) for(int i=r;i>=l;i--)
#define sym() system("pause")
#define mem(x) memset(x,0,sizeof(x))
using namespace std;
int C,T,n,m,k,s[N],ff[M],p[M],sp[M],ss,ans,op,x,y,z;bool f;
const int inf=1e18;
char c[N];
bool a[N],b[N];
void swap(int &x,int &y){int t=x;x=y;y=t;}
int max(int x,int y){return x>y?x:y;}
int min(int x,int y){return x<y?x:y;}
int cmp(int l,int r)
{
	int x=s[r]-(s[l-1]<<r-l+1),y=ss;
	if(r-l+1<n)x<<=n-(r-l+1);
	else y<<=(r-l+1)-n;
	return x^y?x<y:r-l+1<n;
}
bool ck()
{
	fo(i,1,m)s[i]=s[i-1]<<1|b[i];
	bool f=0;
	for(int i=1,j=i+n-1;j<=m&&!f;i++,j++)
		if(s[j]-(s[i-1]<<j-i+1)==ss)
			f=1;
	if(!f)return 0;
	int sum=0;
	for(int i=1;i<=m;i++)
		for(int j=i;j<=m;j++)
			if(cmp(i,j))
				sum++;
	return k==sum;
}
void dfs(int x)
{
	if(x>m){if(ck())f=1;return;}
	b[x]=0;
	dfs(x+1);
	if(f)return;
	b[x]=1;
	dfs(x+1);
}
bool cckk(int l,int r)
{
	
}
int read(){
	int sum=0;bool f=0;char c=getchar();
	for(;c<48||c>57;c=getchar())if(c==45)f=1;
	for(;c>=48&&c<=57;c=getchar())sum=sum*10+(c&15);
	return f?-sum:sum;
}
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	C=read();T=read();
	while(T--)
	{
		n=read();k=read();f=0;ss=0;
		scanf("%s",c+1);
		fo(i,1,n)a[i]=c[i]-48;
		if(C<=3)
		{
			fo(i,1,n)ss=ss<<1|a[i];
			for(m=n;m<=15;m++){dfs(1);if(f)break;}
			if(f)fo(i,1,m)printf("%d",b[i]);
			else printf("Impossible");
			printf("\n");
		}
		else if(C<=6)
		{
			m=0;
			k-=n*(n+1)/2-1;
			if(k<0||(k&&n==1)){printf("Impossible\n");continue;}
			k+=n*(n+1)/2-1;
			fo(i,1,k)ff[i]=inf;
			int x=0;
			fo(i,1,k)
			{
				x+=min(i,n-1);
				if(x>k)break;
				fo(j,x,k)
				{
					if(j==k&&i<n)continue;
					if(ff[j-x]+1<ff[j])
						ff[j]=ff[j-x]+1,p[j]=i,sp[j]=x;
				}
			}
			x=k;
			while(x)
			{
				b[++m]=1;
				fo(i,1,p[x])b[++m]=0;
				x-=sp[x];
			}
			fo(i,2,m)printf("%d",b[i]);
			printf("\n");
		}
		else printf("Impossible\n");
	}
	return 0;
}
