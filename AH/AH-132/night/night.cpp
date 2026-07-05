#include <cstdio>
#define re register
#define getchar getchar_unlocked
#define putchar putchar_unlocked
inline int read()
{
	re int x=0; re char c;
	while((c=getchar())<'0');
	do x=(x<<1)+(x<<3)+(c^48);
	while((c=getchar())>'-');
	return x;
}
void write(int x)
{
	if(x>9) write(x/10);
	putchar(x%10|48);
}
namespace Case3 {
	inline void solve()
	{
		short t; scanf("%hd",&t);
		while(t--)
		{
			int n=read(),x=0,y; read();
			for(re int i=0;i!=n;++i) x^=read();
			y=read();
			if(x==y)
			{
				puts("Yes");
				while(--n) putchar(49),putchar(10);
			}
			else puts("No");
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	short c; scanf("%hd",&c);
	if(c==3) Case3::solve();
	return 0;
}
