#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1003;
int C,T,n,m,a[N],b[N],c[N],l,r;
void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",a+i);
	for(int i=1;i<=m;i++) scanf("%d",b+i);
	if(n==m){
		for(int i=1;i<=n;i++) if(a[i]^b[i]) return puts("No"),void();
		puts("Yes"),putchar('\n');return;
	}else if(m==1){
		int v=0;
		for(int i=1;i<=n;i++) v^=a[i];
		if(v!=b[1]) return puts("No"),void();
		puts("Yes");
		for(int i=1;i<n;i++) printf("1 ");return;
	}
	for(int S=0;S<(1<<n-m);S++){
		l=n,r=2*n-1;
		for(int i=l;i<=r;i++) c[i]=a[i-l+1];
		for(int i=0;i<n-m;i++){
			if(S>>i&1) c[l-1]=c[r-1]^c[r],l--,r-=2;
			else c[r+1]=c[l]^c[l+1],l+=2,r++; 
		}
		bool flag=1;
		for(int i=l;i<=r;i++) if(c[i]^b[i-l+1]) flag=0;
		if(flag){
			puts("Yes");
			for(int i=0;i<n-m;i++) printf("%d ",(S>>i&1)+1);putchar('\n');
			return;
		}
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--) solve();
	return 0;
}

