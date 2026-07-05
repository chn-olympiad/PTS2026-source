#include<bits/stdc++.h>
#define int long long
#define mp(a,b) make_pair(a,b)
using namespace std;

inline int read(){
	int a=0,b=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')	b=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*b;
} 
inline void write(int x){
	if(x<0)	putchar('-'),x=-x;
	if(x>=10)	write(x/10);
	putchar(x%10+48);
}
inline void write1(int x){
	write(x),putchar(' ');
}
inline void write2(int x){
	write(x),putchar('\n');
}
int n,m;
int a[2026],b[2026],c[2026];

int cho[2026];

int include13[2026]; 
int flag=0;
int l,r;
void dfs(int u){
//	for(int i=501;i<=500+n;i++){
//		a[i]=c[i];
//	}
//	putchar('!');
//	for(int i=l;i<=r;i++){
//		write1(a[i]);
//	}
//	putchar('\n');
	if(flag==1)	return;
	if(u==n-m+1){
		l=500+1,r=500+n;
		for(int i=501;i<=500+n;i++){
			a[i]=c[i];
		}
		for(int i=1;i<=n-m;i++){
			if(cho[i]==2){
				l--,a[l]=(a[r]^a[r-1]),r-=2;
			}
			else{
				r++,a[r]=(a[l]^a[l+1]),l+=2;
			}
		}
//		cout<<'^'<<l<<' '<<r<<endl;
		int f=0;
		for(int i=l,j=501;i<=r;i++,j++){
			if(a[i]!=b[j])	f=1;
//			cout<<'$'<<i<<' '<<j<<'|'<<a[i]<<' '<<b[j]<<endl;
		}
		if(f==1)	return;
//		for(int i=l,j=501;i<=r;i++,j++){
//			if(a[i]!=b[j])	f=1;
//			cout<<'$'<<i<<' '<<j<<'|'<<a[i]<<' '<<b[j]<<endl;
//		}
		l=500+1,r=500+n;
		for(int i=501;i<=500+n;i++){
			a[i]=c[i];
		}
//		cout<<'['<<l<<','<<r<<']'<<endl;
//		for(int j=l;j<=r;j++){
//			cout<<a[j]<<' ';
//		}
//		cout<<endl;
		for(int i=1;i<=n-m;i++){
			if(cho[i]==2){
				l--,a[l]=(a[r]^a[r-1]),r-=2;
			}
			else{
				r++,a[r]=(a[l]^a[l+1]),l+=2;
			}
//			cout<<'('<<l<<','<<r<<')'<<endl;
//			for(int j=l;j<=r;j++){
//				cout<<a[j]<<' ';
//			}
//			cout<<endl;
		}
		flag=1;
		for(int i=1;i<=n-m;i++)	include13[i]=cho[i];
		
//		cout<<"Bf3!!"<<endl; 
		return;
	}
//	l--,a[l]=a[r]^a[r-1],r-=2;
	cho[u]=1,dfs(u+1);
//	l++,r+=2,a[l]=c[l],a[r]=c[r],a[r-1]=c[r-1];
//	r++,a[r]=a[l]^a[l+1],l+=2;
	cho[u]=2,dfs(u+1);
//	r--,l-=2,a[l]=c[l],a[r]=c[r],a[l+1]=c[l+1];
} 
void solve(){
//	cout<<"谭总的世界-077"<<endl;
	flag=0;
	n=read(),m=read();
//	cout<<"谭总的世界-078"<<endl;
	for(int i=1;i<=1000;i++)	a[i]=b[i]=c[i]=0;
	for(int i=501;i<=500+n;i++)	a[i]=c[i]=read();
	for(int i=501;i<=500+m;i++)	b[i]=read();
//	cout<<"谭总的世界-079"<<endl;
	l=500+1,r=500+n;
	dfs(1);
	if(flag==0)	puts("No");
	else{
		puts("Yes"); 
//		putchar('#');
		for(int i=1;i<=n-m;i++){
			write1(include13[i]);
		}
		putchar('\n');
	}
}
#undef int
int main(){
	#define int long long
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id=read(),T=read();
	while(T--)	solve();
	return 0;
}//联合省选 2026 rp++  