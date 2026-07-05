#include<bits/stdc++.h>
using namespace std;
const int maxn=15+10;
int C,t,n,k,cnt,anscnt;
int c[maxn],s[maxn],s1[maxn],ans[maxn];
int read()
{
	int ret=0,w=1;char ch;
	while(ch<'0'||ch>'9') {if(ch=='-') w=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {ret=(ret<<3)+(ret<<1)+(ch^48);ch=getchar();}
	return ret*w;
}
void inpu()
{
	n=read(),k=read(),anscnt=99988;
	for(int i=1;i<=n;i++) cin>>s[i];
}
void fuzhi(int l,int r)
{
	cnt=r-l+1;
	for(int i=1;i<=cnt;i++) s1[i]=c[l+i-1];
}
bool check1()
{
	for(int l=1;l+n-1<=cnt;l++)
	{
		bool pan=1;
		for(int i=1;i<=n;i++) if(c[i+l-1]!=s[i]) pan=0;
		if(pan) return true;
	}
	return false;
}
int check2()
{
	int len=min(n,cnt);
	for(int i=1;i<=len;i++)
	{
		if(s1[i]<s[i]) return 1;
		if(s1[i]>s[i]) return 0;
	}
	return n>cnt?1:0;
}
void dfs(int step)
{
//	cout<<"step="<<step<<" ";
	if(step>15||step>anscnt) return;
	if(step>=n)
	{
		bool flag=0;int k1=0;
		for(int l=1;l+n-1<=step;l++)
		{
			fuzhi(l,l+n-1);
			flag|=check1();
		}
		if(flag)
		{
			for(int i=1;i<=cnt;i++) cout<<"c["<<i<<"]="<<c[i]<<'\n';
			for(int l=1;l<=step;l++) for(int r=l;r<=step;r++)
			{
				fuzhi(l,r);
				k1+=check2();
			}
			cout<<"k1="<<k1<<'\n';
			if(k1==k)
			{
				if(anscnt>cnt)
				{
					anscnt=cnt;
					for(int i=1;i<=cnt;i++) ans[i]=s1[i];
				}
			}
		}
	}
	c[step+1]=0;
	dfs(step+1);
	c[step+1]=1;
	dfs(step+1);
}
void solve()
{
	inpu();
	dfs(0);
	if(anscnt==99988) printf("Impossible\n");
	else
	{
		for(int i=1;i<=cnt;i++) cout<<ans[i]<<" ";
		printf("\n");
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read(),t=read();
	while(t--) solve();
	return 0;
}