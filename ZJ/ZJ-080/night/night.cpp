#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=500;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return x*f;
}
int a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,_;c=read();_=read();
	while(_--){
		int n,m;
		n=read();m=read();
		int oo=0;
		for(int i=1;i<=n;i++){
			a[i]=read();
			oo^=a[i];
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
		if(n==m){
			bool flag=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i])flag=1;
			}
			if(!flag)printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		if(m==1){
			if(b[1]==oo){
				printf("Yes\n");
				for(int i=1;i<n;i++)printf("1 ");
				printf("\n");
			}else{
				printf("No\n");
			}
			continue;
		}
	}
	return 0;
}