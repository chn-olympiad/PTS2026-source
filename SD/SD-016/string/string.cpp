#include<iostream>
#include<cstdio>
const int maxn=205;
using namespace std;
int n,k,c,T;
string s;
int a[maxn];
bool has(int S,int T,int len)
{
	bool flg=0;
	for (int i=0;i<len;i++)
	{
		if ((S&T)==T&&(S|T)==S) flg=1;
		S>>=1;
	}
	return flg;
}
bool ok(int S,int T,int len)
{
	int K=0;
	for (int l=0;l<len;l++) for (int r=l;r<len;r++)
	{
		int L=r-l+1,f=0;
		for (int j=0;j<min(L,n);j++)
		{
			bool s=(S&(1<<(j+l))),t=(T&(1<<j));
			if (s&&!t) {f=1;break;}
			if  (!s&&t) {f=1;K++;break;}
		}
		if (!f) K+=(L<n);
	}
	return K==k;
}
void out(int x,int len)
{
	for (int i=1;i<=len;i++) {cout<<(x&1);x>>=1;}
	cout<<'\n';
}
void solve1()
{
	int S=0;
	for (int i=n;i;i--) S=((S<<1)|a[i]);
	for (int len=n;len<=15;len++)
	{
		int ed=(1<<len)-1;
		for (int i=1;i<=ed;i++)
			if (has(i,S,len)&&ok(i,S,len)) {out(i,len);return;}
	}
	cout<<"Impossible"<<'\n';
}
int v[205];
int tp(int k)
{
	int ans=0;
	while (k)
	{
		ans++;int ed=0;
		while(ed*(ed+1)/2<=k) ed++;
		ed--;k-=ed*(ed+1)/2;
		ans+=ed;
	}
	return ans;
}
void solve2()
{
	int ed=n,sum=n-1+n*(n-1)/2;
	int val=sum;
	if (k<=sum)
	{
		cout<<"Impossible"<<'\n';
		return;
	}
	while (sum+n-1<=k) sum+=n-1,ed++;
	k-=sum;int ans=0;
	for (int i=0;i<=n/2;i++)
	{
		v[i]=tp(k+i*(n-1))+ed-i;
		if (v[i]<v[ans]) ans=i;
		sum-=(n-1);if (sum<val) break;
	}
	k+=ans*(n-1);ed-=ans;
	for (int i=1;i<=ed;i++) cout<<0;
	while (k)
	{
		cout<<1;ed=0;
		while(ed*(ed+1)/2<=k&&ed<=n-1) ed++;
		ed--;k-=ed*(ed+1)/2;
		for (int i=1;i<=ed;i++) cout<<0;
	}
	cout<<'\n';
}
void mian()
{
	cin>>n>>k>>s;
	for (int i=1;i<=n;i++) a[i]=(s[i-1]=='1');
	if (k<n-1)
	{
		cout<<"Impossible"<<'\n';
		return;
	}
	if (c<=3) solve1();
	else if (c<=6) solve2();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while (T--) mian();
	return 0;
}
/*
5 2
3 10
000
4 7
00000

*/
