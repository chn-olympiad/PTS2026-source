#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=1e5+5;
int c,T,n,k,ans;
int val[505],w[505];
int f[3005],t[3005];
string s;
void init0() 
{ 
	int num=0;
	memset(f,0x3f3f3f3f,sizeof f);
	memset(t,0,sizeof t);
	f[0]=0;
	for(int i=1;(i+1)*i/2<=3000&&i<=n;++i) 
	{ 
		w[++num]=(i+1)*i/2;
		val[num]=i+1;
	} 
	--w[num];
	w[++num]=n-1;
	val[num]=1;
	for(int i=1;i<=num;++i) 
		for(int j=w[i];j<=3000;++j) 
			if(f[j-w[i]]+val[i]<=f[j]) 
			{ 
				f[j]=f[j-w[i]]+val[i];
				if(i==num) t[j]=t[j-w[i]]+1;
			} 
} 
void chat0() 
{ 
	init0();
	ans=(1+n)*n/2-1;
	if(ans>k) cout<<"Impossible\n";
	else
	{ 
		cout<<s;
		for(int i=1;i<=t[k-ans];++i) 
			cout<<0;
		ans+=t[k-ans]*(n-1);
		for(int i=n;i>=1;--i) 
		{ 
			while(ans+w[i]<=k) 
			{ 
				ans+=w[i];
				cout<<1;
				for(int j=1;j<=i;++j) cout<<0;
			} 
		} 
		cout<<"\n";
	} 
} 
int main() 
{ 
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	while(T--) 
	{ 
		cin>>n>>k>>s;
		if(c>=4&&c<=6) 
		{ 
			chat0();
			continue;
		} 
	} 

	return 0;
} 
