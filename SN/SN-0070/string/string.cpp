#include <bits/stdc++.h>
#define maxn 205
#define maxk 3005
using namespace std;
void im () { cout<<"Impossible"<<'\n'; }
int O;

int n,k,s[maxn];
void work1 ()
{
	int p=(n-1)*n/2;
	if ((k-p)%(n-1)) { im(); return ; }
	p=(k-p)/(n-1); if (p>=1)
	{
		for (int i=1;i<=n+p-1;i++) cout<<0;
		cout<<'\n';
	}
	else im();
}
int t[maxn]; string ans;
string gt (int l)
{
	string p="";
	for (int i=1;i<=l;i++) p+='0'+t[i];
	return p;
}
int pp (int l,int r)
{
	for (int i=0;i<=min(r-l,n-1);i++) if (t[l+i]<s[i+1]) return 1;
		else if (t[l+i]>s[i+1]) return -1;
	if (r-l+1==n) return 0; else if (r-l+1<n) return 1; return -1;
}
bool ch (int l)
{
	int f=0,g=0;
	for (int i=1;i<=l;i++) for (int j=i;j<=l;j++)
	{
		int now=pp(i,j);
		if (now==1) g++; else if (!now) f=1;
	}	return f&&g==k;
}
void dfs (int pos)
{
	if (ch(pos-1)) { ans=min(ans,gt(pos-1)); return ; }
	if (pos==16) return ;
	t[pos]=1; dfs(pos+1); t[pos]=0; dfs(pos+1);
}
void work3 ()
{
	string p="1111111111111111111111111111111111111"; ans=p; dfs(1);
	if (ans<p) cout<<ans<<'\n'; else im(); 
}
void mian ()
{
	cin>>n>>k; for (int i=1;i<=n;i++) { char c; cin>>c; s[i]=c-'0'; }
	if (4<=O&&O<=6) work1(); else if (7<=O&&O<=9) ; else work3();
}
int main ()
{
	freopen ("string.in","r",stdin);
	freopen ("string.out","w",stdout);
	int T; cin>>O>>T; while (T--) mian(); return 0;
}
