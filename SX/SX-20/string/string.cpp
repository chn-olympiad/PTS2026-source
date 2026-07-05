#include <bits/stdc++.h>
using namespace std;
const int N=205;
int ccc;
int n,k;
char s[N];
char plan[N];
int len=0;
bool fx=0;
bool cmp(int x,int y)
{
	for(int i=1;i<=n;i++)
	{
		if(x+i-1>y) return 1;
		if(s[i]>plan[x+i-1]) return 1;
		if(s[i]<plan[x+i-1]) return 0;
	}
	return 0;
}
bool check()
{
	int ct=0;
    for(int i=1;i<=len;i++)
    {
    	bool f=0;
		for(int j=i;j<=len;j++)
		{
	        if(cmp(i,j)) ct++;
		}
	}
	return ct==k;
}
void dfs(int step)
{
	if(fx) return;
	if(step>len)
	{
		if(check())
		{
			fx=1;
			for(int i=1;i<=len;i++) cout<<plan[i];
			cout<<endl;
		}
		return ;
	}
	plan[step]='1';
	dfs(step+1);
	plan[step]='0';
	dfs(step+1);
}
void _main()
{
    cin>>n>>k;
    cin>>(s+1);
    fx=0;
    len=0;
    for(;len<=15;len++)
    dfs(1);
    if(!fx) cout<<"Impossible"<<endl;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>ccc>>t;
	while(t--) _main();
	return 0;
}