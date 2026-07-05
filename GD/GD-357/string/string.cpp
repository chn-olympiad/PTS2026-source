#include<bits/stdc++.h>
using namespace std;
const int N=210;
int csd;
char s1[N],s2[N];int n;
bool check(int l,int r)
{
	int len=r-l+1;
	for(int i=1;i<=min(n,len);i++)
		if(s1[i]!=s2[i+l-1])
			return s1[i]>s2[i+l-1];
	return len<n;
}
bool check1(int l,int r)
{
	if(r-l+1!=n)return 0;
	for(int i=1;i<=n;i++)if(s1[i]!=s2[i+l-1])return 0;
	return 1;
}
void solve()
{
	int kk;cin>>n>>kk;
	scanf("%s",s1+1);
	for(int i=1;i<=15;i++)for(int j=0;j<(1<<i);j++)
	{
		for(int k=1;k<=i;k++)s2[k]=(bool)(j&(1<<k-1))+'0';
		int sum=0,bk=0;
		for(int l=1;l<=i;l++)for(int r=l;r<=i;r++)
		{
			if(check(l,r))sum++;
			if(check1(l,r))bk=1;
		}
		if(sum==kk&&bk)
		{
			for(int k=1;k<=i;k++)cout<<s2[k];cout<<'\n';
			return ;
		}
	}
	cout<<"Impossible"<<'\n';
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>csd;
	int t;cin>>t;
	while(t--)solve();
	return 0;	
}
