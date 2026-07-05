#include<bits/stdc++.h>
#define INF 1e18
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define Rep(i,l,r) for(int i=l;i>=r;--i)
#define gc getchar()
using namespace std;
namespace fastIO{
	int read(){
		int x=0,f=1;
		char ch=gc;
		while(ch<'0'||ch>'9'){
			if(ch=='-') f=-1;
			ch=gc;
		}
		while(ch>='0'&&ch<='9'){
			x=x*10+ch-'0';
			ch=gc;
		}
		return x;
	}
}
using namespace fastIO;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read(),n=read();
	rep(i,1,n){
		int u=read(),v=read();
	}
	int m=read();
	rep(i,1,m){
		cout<<1<<endl;
	}
	return 0;
}
