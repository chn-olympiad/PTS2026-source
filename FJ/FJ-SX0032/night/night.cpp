#include<bits/stdc++.h>
#define int long long
#define gc getchar
#define R read()
#define pb push_back
using namespace std;
int read()
{
	int x=0,f=1;
	char c=gc();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=gc();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+c-'0',c=gc();
	return f*x;
}
void write(int x,char xx)
{
	static int st[35],top=0;
	if(x<0) putchar('-'),x=-x;
	do st[++top]=x%10,x/=10;
	while(x);
	while(top) putchar(st[top]+'0'),top--;
	putchar(xx);
}
#define N 310
int n,m,a[N],b[N],sum;
void kf(){puts("No");}
deque<int>q;
void solve()
{
	n=R,m=R,sum=0;
	for(int i=1;i<=n;i++) a[i]=R,sum^=a[i];
	for(int i=1;i<=m;i++) b[i]=R,sum^=b[i];
	if(sum!=0) return kf();
	for(int i=0;i<30;i++)
	{
		sum=0;
		for(int j=1;j<=n;j++) sum+=(a[j]>>i&1);
		for(int j=1;j<=m;j++) sum-=(b[j]>>i&1);
		if(sum<0) return kf();
	}
	if(m==1)
	{
		puts("Yes");
		for(int i=1;i<=n-1;i++) write(1,' ');
		return;
	}
	else if(n<=16)
	{
		for(int i=0;i<(1ll<<(n-m));i++)
		{
			q.clear();
			for(int j=1;j<=n;j++)q.push_back(a[j]);
			for(int j=0;j<n-m;j++)
			{
				int x=0;
				if(i>>j&1) x^=q.back(),q.pop_back(),x^=q.back(),q.pop_back(),q.push_front(x);
				else x^=q.front(),q.pop_front(),x^=q.front(),q.pop_front(),q.push_back(x);
			}
			for(int j=0;j<m;j++) if(q[j]!=b[j+1])  goto end;
			puts("Yes");
			for(int j=0;j<n-m;j++)write((i>>j&1)+1,' ');
			puts("");
			return;
			end:;
		}
		puts("No");
	}
	else 
	{
		puts("Yes");
		for(int i=1;i<=n-m;i++)write(1,' ');
		puts("");
	}
}
int T=1,OPP;
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	OPP=R,T=R;
	while(T--) solve();
	return 0;
}
