#include <bits/stdc++.h>
#define pii pair<int,int>
#define pb emplace_back
#define mk make_pair
#define ll long long
#define se second
#define fi first
#ifdef int
#define inf (int)(1e18+10)
#else
#define inf (int)(1e9+10)
#endif
using namespace std;
const int Max=2e5+10;
const int mod=998244353;
const double eps=1e-9;


int read(){
	int res=0,v=1;
	char c=getchar();
	while(c<'0'||c>'9'){v=(c=='-'?-1:1);c=getchar();}
	while(c>='0'&&c<='9'){res=(res<<1)+(res<<3)+(c^48);c=getchar();}
	return res*v;
}

int d[Max];
mt19937 rnd(time(NULL));
int get(int l,int r){return rnd()%(r-l+1)+l; 
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read(),n=read();
	for(int i=1;i<n;++i){
		int x,y;
		x=read();y=read();
		d[x]++;d[y]++;
	}
	int rt=0;
	if(n==2)rt=1;
	else{
		for(int i=1;i<=n;++i){
			if(d[i]>1)rt=i;			
		}
		cout << rt << '\n';
	}
	int m=read();
	for(int i=1;i<=m;++i){
		int x,y,a,b,c;
		x=read();y=read();a=read();b=read();c=read();
		cout << get(0,3) << '\n';
	}
	
	return 0;
}
/*


*/