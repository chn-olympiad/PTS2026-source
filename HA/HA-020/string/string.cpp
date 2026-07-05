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
int n,k;
char s[1003],t[1003];

int cmp(int l,int r)
{
	for (int i=l,j=1;j<=n||i<=r;i++,j++)
	{
		char c;
		if (i>r) c='\0';
		else c=t[i];
		if (c>s[j]) return 1;
		if (c<s[j]) return -1;
	}
	return 0;
}

bool chk(int len,int x)
{
	for (int i=0;i<len;i++) t[i+1]=((x>>i)&1)+'0';
	bool flag=0;
	for (int i=1;i+n-1<=len;i++)
	{
		if (cmp(i,i+n-1)==0) flag=1;
	}
	if (!flag) return 0;
	int cnt=0;
	for (int i=1;i<=len;i++)
	{
		for (int j=i;j<=len;j++)
		{
			if (cmp(i,j)==-1) cnt++;
		}
	}
	return cnt==k;
}

void solve1()
{
	for (int len=n;len<=15;len++)
	{
		int lim=(1<<len);
		for (int i=0;i<lim;i++)
		{
			if (chk(len,i))
			{
				for (int j=0;j<len;j++) putchar(((i>>j)&1)+'0');
				return;
			}
		}
	}
	printf("Impossible");
	return;
}

void solve()
{
	n=read();k=read();
	scanf("%s",s+1);
//	if (id==1||id==2||id==3)
//	{
		solve1();
//	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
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
