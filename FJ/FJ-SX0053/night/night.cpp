#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
int id,T,n,m,a[N],b[N],c[N];
inline ll read(){
	ll x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0' || ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
inline void solve1(){
	ll sum=0;
	for(int i=1;i<=n;i++) sum^=a[i];
	if(sum==b[1]){
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("1 ");
		printf("\n");
	}else printf("No\n");
}
inline void solve2(){
	ll sum=0;
	bool flag1=0,flag2=0;
	for(int i=1;i<=n;i++){
		if(a[i]==b[1]) flag1=1;
		if(a[i]==b[2]) flag2=1;
		sum^=a[i];
	}
	if(flag1 && (sum^b[1])==b[2]) printf("Yes\n");
	else if(flag2 && (sum^b[2])==b[1]) printf("Yes\n");
	else{
		bool flag=0;
		ll tmp=0;
		for(int i=1;i<=n;i++){
			tmp=0;
			for(int j=i;j<=n;j++){
				tmp^=a[j];
				if(tmp==b[1] || tmp==b[2]){
					flag=1;
					break;
				}
			}
			if(flag) break;
		}
		if(flag) printf("Yes\n");
		else printf("No\n");
	}
}
inline void solve(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	if(id==3) solve1();
	else if(id==4 || id==5 || id==6) solve2();
	else solve1();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	id=read(),T=read();
	while(T--) solve();
	return 0;
}
