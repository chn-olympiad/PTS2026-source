#include<bits/stdc++.h>
using namespace std;
int t;
int yu[55];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c;
	cin>>c>>t;
	for(int i=1;i<=50;++i)
		yu[i] += yu[i-1] + i;
	while(t--){
		int n,k;
		string a;
		cin>>n>>k;
		cin>>a;
		bool op = 0;
		for(int i=0;i<n;++i){
			if( a[i] != '0' )
				op = 1;
		}
		if( op == 0 ){
			if( n == 1 ){
				cout<<"Impossible"<<endl;
				continue;
			}
			yu[n]--;
			int qw = yu[n];
			if( k < qw){
				cout<<"Impossible"<<endl;
				continue;
			}
			k -= qw;
			int er = k / ( n - 1 ) ;
			k -= er * ( n - 1 );
			int ans = er + k * 2;
			int io = er;
			while( er > 0 ){
				k += n - 1;
				er--;
				int kskbl = k;
				int zdjd = er;
				for(int i=n;i>=1;i--)
					if( kskbl >= yu[i] ){
						zdjd += kskbl / yu[i] * ( i + 1 );
						kskbl %= yu[i];
					}
				if( ans > zdjd ){
					ans = zdjd;
					io = er;
				}
			}			
			if(io > er){
				k -= ( io - er ) * ( n - 1 );
				er = io;
			}
			while(er--)
				cout<<"0";
			cout<<a;
			for(int i=n;i>=1;i--)
				if( k >= yu[i] ){
					while(k >= yu[i]){
						k -= yu[i];
						cout<<1;
						for(int j=1;j<=i;++j)
							cout<<0;
					}
				}
			cout<<endl;
			++yu[n];
		}
	}
	return 0;
}
