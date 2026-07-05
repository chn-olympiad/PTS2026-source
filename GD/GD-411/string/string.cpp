#include <bits/stdc++.h>
using namespace std;

int c,tt,n,k,t;
char s[20010],nw[20010];
bool flag=0;
int check(int len)
{
	bool zc=0;
	for(int i=1;i+t-1<=len;i++)
	{
		bool flag=1;
		
		for(int j=1;j<=t;j++)
		{
			if(s[j]!=nw[i+j-1]) 
			{
				flag=0;
				break;
			}
		}
		if(flag) 
		{
			zc=1;
			break;
		}
	}
	if(!zc) return 0;
//	for(int i=1;i<=len;i++) cout<<nw[i];cout<<endl;
	long long cnt=0;
	for(int l=1;l<=len;l++)
	{
		for(int r=l;r<=len;r++)
		{
			int flag=0;
			int i1=1,i2=l;
			while(i1<=t && i2<=r)
			{
				if(s[i1]>nw[i2]) 
				{
					flag=1;
					break;
				}
				if(s[i1]<nw[i2]) 
				{
					flag=2;
					break;
				}
				i1++;i2++;
			}
			if(flag==1) cnt++;
			if(flag==0)
			{
				if(t>r-l+1) cnt++;
			}
			if(cnt>k) return 0;
		}
	}
	if(cnt==k) return 1;
	else return 0;
}
void dfs(int u,int c)
{
//	cout<<u<<" "<<c<<endl;
	if(u==c+1)
	{
		if(check(c)) flag=1;
		return;
	}
	nw[u]='0';
	dfs(u+1,c);
	if(flag) return;
	nw[u]='1';
	dfs(u+1,c);
	if(flag) return;
}
string sa;
/*
4 5
3 6
000
*/

void solve()
{
	int qdl=0;
	long long cnt=0;
	for(int i=1;i<=t;i++) sa+=s[i];
	for(int i=1;i<=t;i++)
	{
		cnt+=min(t-2,qdl)+1;
		qdl++;
	}
	if(cnt>k)
	{
		puts("Impossible");
		return;
	}
	while(1)
	{
		if(cnt==k) break;
		long long del=min(t-2,qdl)+1;
		if(cnt+del>k)
		{
			sa+='1';
			qdl=0;
			del=1;
		}
		cnt+=del;
		qdl++;
		sa+='0';
		if(cnt==k) break;
	}
	cout<<sa<<endl;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&tt);
	while(tt--)
	{
		flag=0;
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		if(c>7)
		{
			puts("Impossible");
			continue;
		}
		t=strlen(s+1);
		if(c<=6 && c>=4)
		{
			solve();
			continue;
		}
		flag=0;
		for(int i=1;i<=15;i++)
		{
			dfs(1,i);
			if(flag)
			{
				for(int j=1;j<=i;j++) cout<<nw[j];
				cout<<endl; 
				break;
			}
		}
		if(!flag) puts("Impossible");
		flag=0;
	}
	return 0;
} 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
