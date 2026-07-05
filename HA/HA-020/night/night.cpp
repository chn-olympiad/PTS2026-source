#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int read()
{
	int x=0,f=1;
	char ch=getchar();
	while (!(ch>='0'&&ch<='9'))
	{
		if (ch=='-') f=-f;
		ch=getchar();
	}
	while (ch>='0'&&ch<='9')
	{
		x=(x<<1)+(x<<3)+ch-'0';
		ch=getchar();
	}
	return x*f;
}

void prin(int x)
{
	if (x<0)
	{
		putchar('-');
		prin(-x);
		return;
	}
	if (x>9) prin(x/10);
	putchar(x%10+'0');
}

int id;
int n,m;
int a[502],b[502];
int op[502];

bool chk()
{
	deque<int> q;
	for (int i=1;i<=n;i++) q.push_back(a[i]);
	for (int i=1;i<=n-m;i++)
	{
		if (op[i]==1)
		{
			int x=q.front();
			q.pop_front();
			int y=q.front();
			q.pop_front();
			q.push_back(x^y);
		}
		else
		{
			int x=q.back();
			q.pop_back();
			int y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
	}
	for (int i=1;i<=m;i++)
	{
		int x=q.front();
		q.pop_front();
		if (x!=b[i]) return 0;
	}
	return 1;
}

void solve1()
{
	int lim=(1<<(n-m));
	for (int i=0;i<lim;i++)
	{
		for (int j=0;j<n-m;j++) op[j+1]=((i>>j)&1)+1;
		if (chk())
		{
			printf("Yes\n");
			for (int j=1;j<=n-m;j++) printf("%d ",op[j]);
			return;
		}
	}
	printf("No");
	return;
}

void solve3()
{
	int s=0;
	for (int i=1;i<=n;i++) s^=a[i];
	if (s==b[1])
	{
		printf("Yes\n");
		for (int i=1;i<=n-m;i++) printf("1 ");
		return;
	}
	printf("No");
}

void solve()
{
	n=read();
	m=read();
	for (int i=1;i<=n;i++) a[i]=read();
	for (int i=1;i<=m;i++) b[i]=read();
	if (m==1)
	{
		solve3();
		return;
	}
	if (n-m<=16)
	{
		solve1();
		return;
	}
	int s=0;
	for (int i=1;i<=n;i++) s^=a[i];
	for (int i=1;i<=m;i++) s^=b[i];
	if (s!=0) printf("No");
	else
	{
		printf("Yes\n");
		for (int tem=1;tem<=100;tem++)
		{
			for (int i=1;i<=n-m;i++) op[i]=rand()%2+1;
			if (chk())
			{
				for (int i=1;i<=n-m;i++) printf("%d ",op[i]);
				return;
			}
		}
		for (int i=1;i<=n-m;i++) printf("%d ",op[i]);
	}
	return;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	int t;
	id=read();
	t=read();
	while (t--)
	{
		solve();
		if (t) putchar('\n');
	}
	cout<<endl;
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
