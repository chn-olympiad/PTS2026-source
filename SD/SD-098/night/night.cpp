//when you use vector or deque.jpg
//by OldDriverTree
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end()
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
const int N=251;
int c,T,n,m,a[N],b[N];

int read() {
	int x=0; bool f=true; char c=0;
	while (!isdigit(c) ) f&=(c!='-'),c=getchar();
	while (isdigit(c) ) x=x*10+(c&15),c=getchar();
	return f?x:-x;
}
namespace Subtask1
{
	void main()
	{
		while (T--)
		{
			n=read(),m=read();
			for (int i=0;i<n;i++) a[i]=read();
			for (int i=0;i<m;i++) b[i]=read();
			bool ans=false;
			for (int S=0;S<1<<n-m;S++)
			{
				deque<int> q;
				for (int i=0;i<n;i++) q.push_back(a[i]);
				for (int i=0;i<n-m;i++)
					if (S>>i&1) {
						int x=q.front(); q.pop_front();
						int y=q.front(); q.pop_front();
						q.push_back(x^y);	
					}
					else {
						int x=q.back(); q.pop_back();
						int y=q.back(); q.pop_back();
						q.push_front(x^y);
					}
				bool can=true;
				for (int i=0;i<m;i++)
				if (q[i]!=b[i]) can=false;
				if (can) {
					puts("Yes"),ans=true;
					for (int i=0;i<n-m;i++)
					printf(S>>i&1?"1 ":"2 ");
					putchar('\n'); break;
				}
			}
			if (!ans) puts("No");
		}
	}
}
namespace Subtask2
{
	void main()
	{
		while (T--)
		{
			n=read(),m=read(); int sum=0;
			for (int i=0;i<n;i++) a[i]=read(),sum^=a[i];
			if (sum!=read() ) puts("No");
			else {
				puts("Yes");
				for (int i=0;i<n-m;i++)
				printf("1 "); putchar('\n');
			}
		}	
	} 
}
namespace Subtask3
{
	int pre[N];
	map<int,int> tax;
	void main()
	{
		while (T--)
		{
			n=read(),m=read(); int p,q;
			if (!(n%3) ) p=1,q=0;
			else if (n%3==1) p=0,q=2;
			else p=2,q=1;
			for (int i=1;i<=n;i++)
			a[i]=read(),pre[i]=pre[i-1]^a[i];
			for (int i=0;i<m;i++) b[i]=read();
			bool can=false;
			for (int i=1;i<=n;i++) {
				if (i%3!=p) tax[pre[i-1] ]=i;
				if (i%3==q&&tax[pre[i]^b[0] ]) can=true;
			}
			tax.clear();
			for (int i=n-1;i;i--) {
				tax[pre[i] ]=i;
				if (i%3==p&&tax[pre[i-1]^b[1] ]) can=true;
			}
			tax.clear();
			puts(can?"Yes":"No");
			if (can) {
				for (int i=0;i<n-m;i++) printf("1 ");
				putchar('\n');
			}
		}
	}
}
main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),T=read();
	if (c<3) Subtask1::main();
	else if (c==3) Subtask2::main();
	else Subtask3::main();
	return 0;
}
/*
我会 1,2,3,
这也是题？？？
考虑打表 
要么 1 是一段区间，要么 0 是一段区间 
对于前者，l 不为 3k+1，r 为 3k,l<=r 
对于后者，l 为 3k+1，l<=r
n=3k,l 不为 3k+1,r=3k l=3k+1 
n=3k+1,l 不为 3k,r=3k+2 l=3k
n=3k+2,l 不为 3k+2,r=3k+1,l=3k+2
0000000100
0000001100
0000100000
0000111100
0001100000
0001111100
0100000000
0111100000
0111111100

1100000000
1100000001
1100000111
1100001111
1100111111
1101111111
1111100000
1111100001
1111100111
1111101111
1111111100
1111111101
13:15 18pts 
*/
