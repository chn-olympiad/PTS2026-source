#include<bits/stdc++.h>
#define int long long
#define rd read()
using namespace std;
inline int read(){
	int x=0,s=1,ch=getchar();
	while((ch<'0'||ch>'9')&&ch!='-')ch=getchar();
	if(ch=='-')s=-1,ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return s*x;
}
const int N=5005;
int n,m,c,a[N],b[N],A[N];
inline void sol(){
	n=rd,m=rd;
	for(int i=1;i<=n;++i)a[i]=rd;
	for(int i=1;i<=m;++i)b[i]=rd;
	if(m==1){
		int s=0;
		for(int i=1;i<=n;++i)s^=a[i];
		if(s==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i)
				cout<<1<<' ';
			cout<<'\n';
		}else cout<<"No\n";
		return;
	}
	int S=(1<<n-m)-1;
	for(int i=0;i<=S;++i){
		int l=n+1,r=2*n,fl=0;
		for(int j=l;j<=r;++j)A[j]=a[j-n];
		for(int j=0;j<n-m;++j)
			if(i>>j&1)A[r+1]=A[l]^A[l+1],l+=2,++r;
			else A[l-1]=A[r]^A[r-1],r-=2,--l;
		for(int j=l;j<=r;++j)
			if(A[j]!=b[j-l+1]){fl=1;break;}
		if(!fl){
			cout<<"Yes\n";
			for(int j=0;j<n-m;++j)cout<<2-(i>>j&1)<<' ';
			cout<<'\n';return;
		}
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=rd;int T=rd;
	while(T--)sol();
	return 0;
}
