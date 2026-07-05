#include<bits/stdc++.h>
using namespace std;
template<typename T>
inline void read(T &x){
	x=0;
	int f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	x*=f;
	return;
}
template<typename T>
inline void write(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0'); 
}
typedef long long ll;
typedef pair<int,int> PII;
const int N=3e2+5;
int ca,n,m,a[N],b[N],c[N],op[N];
void solve(){
	read(n);read(m);
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=m;i++) read(b[i]);
	if(n==m){
		bool same=true;
		for(int j=1;j<=n;j++) same&=(a[j]==b[j]);
		if(!same) puts("No");
		else puts("Yes");
		putchar('\n');
		return;
	}
	if(ca<=2){
		int S=(1<<n-m)-1;
		for(int i=0;i<=S;i++){
			for(int j=0;j<n-m;j++) op[j]=((i>>j)&1);
			for(int j=n+1;j<=2*n;j++) c[j]=a[j-n];
			int l=n+1,r=2*n;
			for(int j=0;j<n-m;j++){
				if(!op[j]){
					c[++r]=(c[l]^c[l+1]);
					l+=2;
				}
				else{
					c[--l]=(c[r]^c[r-1]);
					r-=2;
				}
			}
			bool same=true;
			for(int j=l;j<=r;j++) same&=(b[j-l+1]==c[j]);
//			cout<<i<<'\n';
//			for(int j=l;j<=r;j++) cout<<c[j]<<' ';
//			cout<<'\n';
			if(same){
				puts("Yes");
				for(int j=0;j<n-m;j++) putchar(op[j]+'1'),putchar(' ');
				putchar('\n');
				return;
			}
		}	
		puts("No");
	}
	else puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T=1;
	read(ca);read(T);
	while(T--) solve();
	return 0;
}
