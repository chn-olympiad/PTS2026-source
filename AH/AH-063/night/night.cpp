#include<bits/stdc++.h>
using namespace std;
const int N=260;
int a[N],b[N];
int l,r,s[3*N],ans1[N];
int n,m;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		s=s*10+ch-'0';
		ch=getchar();
	}
	return s*f;
}

bool check()
{
	for(int i=l;i<=r;i++)
		if(s[i]!=b[i-l+1]) return false;
	return true;
}

bool dfs(int dep)
{
	if(dep>n-m) return check();
	ans1[dep] = 1;
	int x=s[l],y=s[l+1];
	s[r+1]=s[l]^s[l+1];
	l+=2,r++;
	if(dfs(dep+1)) return true;
	l-=2,r--;
	s[l]=x,s[l+1]=y;
	
	ans1[dep]=2;
	x = s[r] , y=s[r-1];
	s[l-1] = s[r]^s[r-1];
	r-=2 , l--;
	if(dfs(dep+1)) return true;
	r+=2,l++;
	s[r]=x,s[r-1]=y;
	return false;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--)
	{
		n=read(),m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(c==3)
		{
			int ans=0;
			for(int i=1;i<=n;i++)
				ans^=a[i];
			if(ans!=b[1]) {puts("No");continue;}
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				cout<<1<<' ';
			puts("");
			continue;
		}
		if(c<=2)
		{
			for(int i=n+1;i<=2*n;i++)
				s[i]=a[i-n];
			l=n+1,r=2*n;
			if(!dfs(1)) {puts("No");continue;}
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				cout<<ans1[i]<<' ';
			puts("");
			continue;
		}
		int x=0,y=0;
		for(int i=1;i<=n;i++) x^=a[i];
		for(int i=1;i<=m;i++) y^=b[i];
		if(x!=y) {puts("No");continue;}
		if(n==m) {
			bool pd=true;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i]) {pd=false;break;}
			if(pd) puts("Yes"),puts("");
			else puts("No");
			continue;
		}
		puts("Yes");
		for(int i=1;i<=n-m;i++)
			cout<<i%2<<' ';
		puts("");
	}
	return 0;
}
