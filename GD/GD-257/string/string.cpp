#include<bits/stdc++.h>
using namespace std;
char t[1145],s[1145],ans[1145];
int n,k,ansx;

int cnt=0;
bool f=false;
void dfs(int x)
{
	const int cnt0=cnt;
	const bool f0=f;
	int _=0;
	for(int i=x;i>=1&&x+1-i<=n;i--)
	{
		if(_==0)
		{
			if(t[i]>s[x+1-i])break;
			else if(t[i]<s[x+1-i])_=-1;
			if(_==0&&x-i+1==n)f=true;
		}
		if(_==-1)cnt++;
	}
	if(f&&cnt==k)
	{
		memcpy(ans,t,x+1);
		ansx=x;
		cnt=cnt0,f=f0;
		return;
	}
	++x;
	if(x>=ansx||cnt>k)
	{
		cnt=cnt0,f=f0;
		return;
	}
	t[x]='0';
	dfs(x);
	if(x>=ansx)
	{
		cnt=cnt0,f=f0;
		return;
	}
	t[x]='1';
	dfs(x);
	cnt=cnt0,f=f0;
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;
	scanf("%d %d",&C,&T);
	while(T--)
	{
		scanf("%d %d",&n,&k);
		scanf("%s",s+1);
//		if(C>=4&&C<=6)
//		{
//			//
//			continue;
//		}
		ansx=17;
		dfs(0);
		if(ansx==17)printf("Impossible\n");
		else
		{
			for(int i=ansx;i>=1;i--)putchar(ans[i]);
			putchar('\n');
		}
	}
	return 0;
}
