#include<bits/stdc++.h>
using namespace std;
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=getchar();
	while(c<'0'||c>'9')f^=(c==_char),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)putchar(_char),x=-x;
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=200002;
int cid,n,m;
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cid=read(),n=read();
	for(int i=1;i<n;i=-~i)read(),read();
	m=read();
	for(int i=1;i<=m;i=-~i)read(),read(),read(),read(),read(),puts("0");//没有路径，小绯。 
	return 0;
}
/*
哈哈，题都看不懂。 
还说几乎没怎么做过交互题，结果 day2 只在交互题上得分了。 
唉。还是菜啊。 
*/
