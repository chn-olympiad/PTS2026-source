//石丰源 SN-0032 陕西安康长兴综合高级中学 
#include<queue>
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
#define ll long long
#define ull unsigned long long
#define maxn int(1e5+10)
inline ll read(){
	char c=getchar(); ll t=1,k=0;
	while('0'>c||c>'9'){if(c=='-') t=-1; c=getchar();}
	while('0'<=c&&c<='9'){k=k*10+(c^48); c=getchar();}
	return t*k;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--){
		int n=read(),m=read(),a[maxn],b[maxn];
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(m==1){
			int ans=a[1];
			for(int i=2;i<=n;i++) ans^=a[i];
			if(ans==b[m]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("%d ",1);
				puts("");
			}
			else printf("No\n");
		}
	}
	return 0;
}
