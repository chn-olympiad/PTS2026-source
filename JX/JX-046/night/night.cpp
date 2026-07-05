#include<bits/stdc++.h>
using namespace std;
int t;
int a[1005];
int b[1005];
int qw[1005];
int tot;
bool jk(int f,int m,int l,int r){
	if( f == m ){
		for(int i=1;i<=m;++i)
			if( b[i] != a[l + i - 1] )
				return 0;
		return 1;
	}
	int crh = a[r + 1];
	a[r + 1] = a[l] ^ a[l + 1];
	if( jk( f-1 , m , l + 2 , r + 1 ) == 1 ){
		qw[++tot] = 1;
		return 1;
	} 
	a[r + 1] = crh;
	int sxt = a[l - 1];
	a[l - 1] = a[r] ^ a[r - 1];
	if( jk( f-1 , m , l - 1 , r - 2 ) == 1 ){
		qw[++tot] = 2;
		return 1;
	} 
	a[l - 1] = sxt;
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c;
	cin>>c>>t;
	bool yuio = 0;
	while(t--){
		int n,m;
		cin>>n>>m;
		if(m == 1){
			for(int i=1;i<=n;++i)
				cin>>a[i];
			int qwq = a[1];
			for(int i=2;i<=n;++i)
				qwq ^= a[i];
			int kl; 
			cin>>kl;
			if(qwq == kl){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-1;++i)
					cout<<1<<' ';
				cout<<endl;
			}
			else
				cout<<"No"<<endl;
			for(int i=1;i<=n;++i)
				a[i] = 0;
			continue;
		}
		if(n - m >= 19)
			yuio = 1;
		if(yuio == 1){
			for(int i=1;i<=n;++i)
				cin>>a[i];
			for(int i=1;i<=m;++i)
				cin>>b[i];
			int qwq = a[1];
			for(int i=2;i<=n;++i)
				qwq ^= a[i];
			int ewe = b[1];
			for(int i=2;i<=m;++i)
				ewe ^= b[i];
			if(qwq == ewe){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;++i)
					cout<<1<<" ";
				cout<<endl;
			}
			else
				cout<<"No"<<endl;
			for(int i=1;i<=n;++i)
				a[i] = 0;
			for(int i=1;i<=m;++i)
				b[i] = 0;
			continue;
		}
		for(int i=1+250;i<=n+250;++i)
			cin>>a[i];
		for(int i=1;i<=m;++i)
			cin>>b[i];
		if( jk(n,m,251,n+250) == 1 ){
			cout<<"Yes"<<endl;
			for(int i=tot;i>=1;i--)
				cout<<qw[i]<<' ';
			cout<<endl;
		}
		else
			cout<<"No"<<endl;
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		tot = 0;
	}
	return 0;
}
