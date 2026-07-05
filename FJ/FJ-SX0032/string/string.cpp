#include<bits/stdc++.h>
#define int long long
#define gc getchar
#define R read()
#define pb push_back
using namespace std;
int read()
{
	int x=0,f=1;
	char c=gc();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=gc();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+c-'0',c=gc();
	return f*x;
}
void write(int x,char xx)
{
	static int st[35],top=0;
	if(x<0) putchar('-'),x=-x;
	do st[++top]=x%10,x/=10;
	while(x);
	while(top) putchar(st[top]+'0'),top--;
	putchar(xx);
}
#define N 20
int n,k,m;
string s,t,S[N*N];
bool check()
{
	int tot=0,fl=0;
	S[++tot]=s;
	for(int i=0;i<m;i++) for(int j=1;i+j-1<m;j++) S[++tot]=t.substr(i,j),fl|=(t.substr(i,j)==s);
	if(!fl)return 0;
	sort(S+1,S+tot+1);
	if(S[k+1]==s&&(S[k]<s)) return cout<<t<<'\n',1;
	return 0;
}
void sol()
{
	for(m=n;m<=15;m++)
	{
		for(int i=0;i<(1<<m);i++)
		{
			t="";
			for(int j=0;j<m;j++)t+=(i>>j&1)+'0';
			if(check()) return;
		}
	}
	puts("Impossible");
}
int calc(int n,int x){return n>=x?(2*n-x+2)*(x-1)/2:(n+1)*n/2;}
void los()
{
	if(calc(n,n)>k) puts("Impossible");
	else
	{
		int cnt=n;
		while(k)
		{
			while(calc(cnt,n)<=k) cnt++;
			cnt--;
			for(int i=1;i<=cnt;i++) putchar('0');
			k-=calc(cnt,n),cnt=0;
			if(k) putchar('1');
		}
		puts("");
	}
}
int T=1,OPP;
void solve()
{
	n=R,k=R;
	cin>>s;
	if(OPP<=3) sol();
	else if(OPP>=4&&OPP<=6) los();
	else puts("Impossible");
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	OPP=R,T=R;
	while(T--) solve();
	return 0;
}
