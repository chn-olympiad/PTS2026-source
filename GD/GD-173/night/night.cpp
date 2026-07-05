#include<bits/stdc++.h>
using namespace std;
namespace IO{
	template<typename T>void read(T &x){
	short f=1;x=0;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();x*=f;return;}
	template<typename T>void out_(T x){if(x>9) out_(x/10);putchar(x%10+'0');return;}
	template<typename T>
	void out(T x){if(x<0) putchar('-'),x=-x;out_(x),putchar(' ');return;}
	void endl(){putchar('\n');return;}
}using namespace IO;
const int N=1e5+5;
int c,T,n,m,a[N],b[N],d[N];
void solve(){
	if(n<=16){
		for(int s=0;s<(1<<(n-m));s++){
			int head=2*n+1,tail=head-1;
			for(int i=1;i<=n;i++) d[++tail]=a[i];
			for(int i=0;i<n-m;i++){
				if(!((s>>i)&1)) d[++tail]=(d[head]^d[head+1]),head+=2;
				else d[--head]=(d[tail]^d[tail-1]),tail-=2; 
			}
			bool flag=1;
			for(int i=head;i<=tail;i++)
				if(d[i]!=b[i-head+1]){
					flag=0;
					break;
				}
			if(flag){
				printf("Yes\n");
				for(int i=0;i<n-m;i++){
					if(!((s>>i)&1)) out(1);
					else out(2);
				}
				endl();
				return;
			}
		}
		printf("No\n");
	}
	else if(c>=7&&c<=11){
		int resA=0,resB=0;
		for(int i=1;i<=n;i++) resA^=a[i];
		for(int i=1;i<=m;i++) resB^=b[i];
		if(resA!=resB) printf("No\n");
		else{
			if(n%m==0&&(n/m)%2==0&&m*m<=n){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) out(2);
				endl();
			}
			else printf("No\n");
		}	
	}
	else{
		int resA=0,resB=0;
		for(int i=1;i<=n;i++) resA^=a[i];
		for(int i=1;i<=m;i++) resB^=b[i];
		if(resA!=resB) printf("No\n");
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) out(2);
			endl();
		}	
	}
	return;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c),read(T);
	while(T--){
		read(n),read(m);
		for(int i=1;i<=n;i++) read(a[i]);
		for(int i=1;i<=m;i++) read(b[i]);
		solve();
	}
	return 0;
}

