#include "perm.h"
int a[30005];
int b[30005];
bool yu[30005];
int tot;
std::vector<int> jk;
void init(int c, int t) {	
    return;
}
std::vector<int> perm(int n) {
	for(int i=0;i<n;++i){
		a[i] = 123456789;
		yu[i] = 0;
	}
	int l = 0;
	int r = n - 1;
	bool op = 0;
	int er = n;
	int el = n;
	while( l < r ){
		if( op == 0 ){
			r--;
			int we = query( 0 , r );
			if( er != we ){
				if( yu[ we ] == 0 )
					a[ r + 1 ] = we;
				er = we;
				yu[ we ] = 1;
			}
			if( el != 0 )
				op = 1;
		}
		else{
			++l;
			int we = query( l , n - 1 );
			if( el != we ){
				if( yu[ we ] == 0 )
					a[ l - 1 ] = we;
				el = we;
				yu[ we ] = 1;
			}
			if( er != 0 )
				op = 0;
		}
	}
	for(int i=0;i<n;++i)
		if( yu[i] == 0 )
			b[++tot] = i;
	for(int i=0;i<n;++i)
		if( a[i] == 123456789 ){
			a[i] = b[tot];
			tot--;
		}
	jk.clear();
	for(int i=0;i<n;++i)
		jk.push_back( a[i] );
    return jk;
}



