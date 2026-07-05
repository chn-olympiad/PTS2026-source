#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005;
inline ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
ll a[N],b[N],c,t,n,m;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),t=read();
	while(t--){
		n=read(),m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(m==1){
			ll sdd=0;
			for(int i=1;i<=n;i++) sdd^=a[i];
			if(sdd==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				cout<<endl;
			}
			else printf("No\n");
		}
	}
	return 0;
}