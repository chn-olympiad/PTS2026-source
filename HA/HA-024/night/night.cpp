#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<algorithm>
#define N 20
#define int long long
#define ll long long
#define ul unsigned long long
#define db double
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define rf(i,r,l) for(int i=r;i>=l;i--)
#define sym() system("pause")
#define mem(x) memset(x,0,sizeof(x))
using namespace std;
int C,T,n,m,a[N],b[N],q[N<<2],k,ans,op[N],x,y,z;bool f;
void swap(int &x,int &y){int t=x;x=y;y=t;}
int max(int x,int y){return x>y?x:y;}
int min(int x,int y){return x<y?x:y;}
bool ck()
{
	int l=n+1,r=n*2;
	fo(i,1,n)q[i+n]=a[i];
	fo(i,1,n-m)
		if(op[i]==1)
		{
			x=q[l++];y=q[l++];
			q[++r]=x^y;
		}
		else
		{
			x=q[r--];y=q[r--];
			q[--l]=x^y;
		}
	fo(i,1,m)if(b[i]!=q[i+l-1])return 0;
	return 1;
}
void dfs(int x)
{
	if(x>n-m){if(ck())f=1;return;}
	op[x]=1;
	dfs(x+1);
	if(f)return;
	op[x]=2;
	dfs(x+1);
}
int read(){
	int sum=0;bool f=0;char c=getchar();
	for(;c<48||c>57;c=getchar())if(c==45)f=1;
	for(;c>=48&&c<=57;c=getchar())sum=sum*10+(c&15);
	return f?-sum:sum;
}
signed main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	C=read();T=read();
	while(T--)
	{
		n=read();m=read();f=0;
		fo(i,1,n)a[i]=read();
		fo(i,1,m)b[i]=read();
		dfs(1);
		if(f)
		{
			printf("Yes\n");
			fo(i,1,n-m)printf("%lld ",op[i]);
		}
		else printf("No");
		printf("\n");
	}
	return 0;
}
