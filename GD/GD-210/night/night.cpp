#include<bits/stdc++.h>
using namespace std;
int in()
{
	int k=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9')k=k*10+c-'0',c=getchar();
	return k*f;
}
void out(int x)
{
	if(x<0)putchar('-'),x=-x;
	if(x<10)putchar(x+'0');
	else out(x/10),putchar(x%10+'0');
}
const int N=300;
int a[N],b[N],c;
void solve1()
{
	int n=in(),m=in();
	for(int i=1;i<=n;i++)a[i]=in();
	for(int i=1;i<=m;i++)b[i]=in();
	int k=n-m;
	for(int S=0;S<(1<<k);S++)
	{
		deque<int>q;
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=0;i<k;i++)
		{
			int a,b;
			if((S>>i)&1)a=q.back(),q.pop_back(),b=q.back(),q.pop_back(),q.push_front(a^b);
			else a=q.front(),q.pop_front(),b=q.front(),q.pop_front(),q.push_back(a^b);
		}
		int fl=1;
		for(int i=1;i<=m&&fl;i++,q.pop_front())if(q.front()!=b[i])fl=0;
		if(fl)
		{
			printf("Yes\n");
			for(int i=0;i<k;i++)out(((S>>i)&1)+1),putchar(' ');
			putchar('\n');return;
		}
	}
	printf("No\n");
}
void solve2()
{
	int n=in(),m=in(),sum=0;
	for(int i=1;i<=n;i++)a[i]=in(),sum^=a[i];
	for(int i=1;i<=m;i++)b[i]=in();
	if(sum!=b[1])return printf("No\n"),void();
	printf("Yes\n");
	for(int i=1;i<=n-m;i++)putchar('1'),putchar(' ');
	putchar('\n');
}
void work()
{
	if(c<=2||c==17||c==18||c==19)solve1();
	else solve2();
}
int main()
{
//	system("checker.exe night1.in night.out");return 0;
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	c=in();for(int t=in();t--;work());
	return 0;
}
