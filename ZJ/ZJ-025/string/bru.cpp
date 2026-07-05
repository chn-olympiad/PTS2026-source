#include<iostream>
using namespace std;
const int N=205;
char s[N],t[N];
namespace sub1
{
int n,k;
int chk(int len,int sta)
{
	for(int i=1;i<=len;++i)t[i]='0'+(sta>>i-1&1);
	t[len+1]=0;
	int flg=0;
	for(int i=1;i+n-1<=len;++i)
	{
		int fl=1;
		for(int j=1;j<=n;++j)fl&=s[j]==t[i+j-1];
		if(fl){flg=1;break;}
	}
	if(!flg)return 0;
	int r=0;
	for(int i=1;i<=len;++i)
	{
		int p=0;
		while(t[i+p]==s[1+p])++p;
		if(p==n)r+=n-1;
		else if(t[i+p]<s[1+p])r+=len-i+1;
		else r+=p;
	}
	return r==k;
}
void ATRI()
{
	cin>>n>>k>>s+1;s[n+1]='!';
	for(int i=n;i<=15;++i)for(int sta=0;sta<1<<i;++sta)if(chk(i,sta))
		{for(int j=0;j<i;++j)cout<<(sta>>j&1);cout<<"\n";return;}
	cout<<"Impossible\n";
	
}
}
namespace sub2
{
void ATRI()
{
	int n,k;cin>>n>>k;
	for(int i=1;i<=n;++i)k-=i-1;
	if(k<0){cout<<"Impossible\n";return;}
	if(n==1&&k){cout<<"Impossible\n";return;}
	for(int i=1;i<=n;++i)cout<<0;
	int nw=k-1;
	int ct=0;
	while(k)
	{
		if(k>=nw)k-=nw,nw=min(nw+1,n-1),cout<<0;
		else cout<<"10",--k,nw=1;
		if(++ct>1000)break;
	}
	cout<<"\n";
}
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,t;cin>>c>>t;
	if(c<=3)while(t--)sub1::ATRI();
	// else if(c<=6)while(t--)sub2::ATRI();
	return 0;
}