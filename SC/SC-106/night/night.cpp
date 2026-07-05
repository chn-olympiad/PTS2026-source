#include<bits/stdc++.h>
#define int long long
#define wl while
#define fi first
#define se second
#define pr put
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
using namespace std;
const int M=505;
inline int read(){
	int sum=0,k=1;char c=getchar();
	wl(c>'9'||c<'0'){if(c=='-')k=-1;c=getchar();}
	wl(c>='0'&&c<='9'){sum=sum*10+c-48;c=getchar();}
	return sum*k;
}inline void wr(int x){printf("%lld",x);}



int n,m,a[M],b[M],tail,head;
inline bool check(){
	rep(i,1,m,1) if(b[i]!=a[head+i-1]) return 0;
	return 1;
}
inline void work(){
	n=read();m=read();
	rep(i,1,n,1) a[i]=read();
	rep(i,1,m,1) b[i]=read();
	if(n==m){
		bool ok=false;
		rep(i,1,n,1) if(a[i]!=b[i]) ok=1;
		if(ok) return cout<<"No"<<'\n',void();
		else return cout<<"Yes"<<'\n'<<'\n',void();
	}
	if(m==1){
		int xx=b[1],oo=0;
		rep(i,1,n,1) oo^=a[i];
		if(oo==xx){
			cout<<"Yes"<<'\n';
			rep(i,1,n-1,1) cout<<1<<' ';cout<<'\n';
			return void();
		}else{
			cout<<"No"<<'\n';
			return void();
		}
	}
	if(n<=16){
		rep(s,0,(1<<(n-m))-1,1){
			rep(i,1,n,1) a[i+100]=a[i];
			head=101;tail=100+n;
			bitset<16>vis=s;
			rep(i,0,n-m-1,1){
				if(vis[i]==0){
					a[--head]=a[tail]^a[tail-1];
					tail-=2;
				}else{
					a[++tail]=a[head]^a[head+1];
					head+=2;
				}
			}
			if(check()){
				cout<<"Yes"<<'\n';
				rep(i,0,n-m-1,1) if(vis[i]==0) cout<<"2 ";else cout<<"1 ";
				cout<<'\n';
				return void();
			}
		}
		cout<<"No"<<'\n';
		return void();
		
		
	}
}
inline void test(int x){int T=x;wl(T--)work();}
int c,t;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();
	t=read();
	test(t) ;
	return 0;
}