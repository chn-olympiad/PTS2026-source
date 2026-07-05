#include<bits/stdc++.h>
#define LOCAL
using namespace std;
int rd()
{
	int s=0,g=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')g=-1;c=getchar();}
	while(isdigit(c)){s=(s<<3)+(s<<1)+(c-'0');c=getchar();}
	return s*g;
}
void wt(int x)
{
	if(x<0){x=-x;putchar('-');}
	if(x>9){wt(x/10);}
	putchar(x%10+'0');
}
const int N=255;
int c,t;
int n,m,ans[N];
int a[N],b[N],tmp[N];
deque<int> op;
bool dfs(int stp)
{
	if(stp==n-m+1)
	{
		int fl=1;
		for(int i=1;i<=m;i++)
		{
			tmp[i]=op.front();
			op.pop_front();
		}
		for(int i=1;i<=m;i++)
		{
			if(tmp[i]!=b[i])
			{
				fl=0;
				break;
			}
		}
		if(fl)return true;
		for(int i=1;i<=m;i++)
		{
			op.push_back(tmp[i]);
		}
		return false;
	}
	int t1,t2;
	t1=op.front();op.pop_front();
	t2=op.front();op.pop_front();
	op.push_back(t1^t2);
	ans[stp]=1;
	if(dfs(stp+1))return true;
	op.push_front(t2),op.push_front(t1);
	op.pop_back();
	
	t1=op.back();op.pop_back();
	t2=op.back();op.pop_back();
	op.push_front(t1^t2);
	ans[stp]=2;
	if(dfs(stp+1))return true;
	op.push_back(t2),op.push_back(t1);
	op.pop_front();
	
	return false;
}
int main()
{
	#ifdef LOCAL
		freopen("night.in","r",stdin);
		freopen("night.out","w",stdout);
	#endif
	c=rd(),t=rd();
	while(t--)
	{
		while(op.size())op.pop_back();
		n=rd();m=rd();
		for(int i=1;i<=n;i++)
		{
			a[i]=rd();
			op.push_back(a[i]);
		}
		for(int i=1;i<=m;i++)
		{
			b[i]=rd();
		}
		if(dfs(1))
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)
			{
				wt(ans[i]);putchar(' ');
			}
			puts("");
		}
		else
		{
			puts("No");
		}
	}
	#ifdef LOCAL
		fclose(stdin);
		fclose(stdout);
	#endif
	return 0;
}
