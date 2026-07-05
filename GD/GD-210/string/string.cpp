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
const int N=210;
void work()
{
	int n=in(),k=in();
	string s="";
	char c=getchar();
	while(c!='0'&&c!='1')c=getchar();
	for(int i=1;i<=n;i++)s.push_back(c),c=getchar();
	for(int l=1;l<=15;l++)
	{
		for(int S=0;S<(1<<l);S++)
		{
			bool fl=0;int cnt=0;
			for(int i=0;i<l;i++)
			{
				string t="";
				for(int j=i;j<l;j++)
				{
					t.push_back(((S>>j)&1)+'0');
					if(t==s)fl=1;
					if(t<s)cnt++;
				}
			}
			if(cnt==k&&fl)
			{
				for(int i=0;i<l;i++)out((S>>i)&1);
				putchar('\n');return;
			}
		}
	}
	printf("Impossible\n");
}
int main()
{
//	system("fc string1.ans string.out");return 0;
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	in();for(int t=in();t--;work());
	return 0;
}
