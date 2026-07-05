#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define N 502
using namespace std;
void read(int &x){
	char c=getchar();
	while(c<'0'||c>'9') c=getchar();
	x=0;
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return ;
}
int C,T,n,m,a[N],b[N],c[N*3];
void bl(){
	int k=n-m,l,r;
	for(int i=0;i<(1<<k);i++){
		l=1+N,r=n+N;
		for(int j=1;j<=n;j++) c[j+N]=a[j];
		for(int j=0;j<k;j++){
			if(i&(1<<j))
				c[++r]=c[l]^c[l+1],l+=2;
			else c[--l]=c[r]^c[r-1],r-=2;
		}	
		bool tot=0;
		for(int j=l;j<=r;j++)
			if(c[j]!=b[j-l+1]){tot=1; break;}
		if(!tot){
			printf("Yes\n");
			for(int j=0;j<k;j++) printf((i&(1<<j))?"1 ":"2 "); putchar('\n');
//			for(int i=l;i<=r;i++) cout<<c[i]<<" "; cout<<endl;
			return ;
		}
	}
	printf("No\n");
}
int p[35];
void insert(int x){
	for(int i=30;i>=0;i--){
		if(x&(1<<i)){
			if(p[i]) x^=p[i];
			else {
				p[i]=x;
				return ;
			}
		}
	}
}
bool find(int x){
	for(int i=30;i>=0;i--) if((x&(1<<i))&&p[i]) x^=p[i];
	return x==0;
}
void solve2(){
	int A=0,B=0;
	for(int i=1;i<=n;i++) A^=a[i],insert(a[i]);
	for(int i=1;i<=m;i++) B^=b[i];
	for(int i=1;i<=m;i++){
		if(!find(b[i])){
			printf("No\n");
			return ;
		}
	}
	if(A==B){
		printf("Yes\n");
		for(int i=0;i<n-m;i++) printf("0 "); putchar('\n');
	}
	else printf("No\n");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(C),read(T);
	while(T--){
		read(n),read(m);
		for(int i=1;i<=n;i++) read(a[i]);
		for(int i=1;i<=m;i++) read(b[i]);
		if(n<=20) bl();
		else
			solve2();
	}
	return 0;
} 
