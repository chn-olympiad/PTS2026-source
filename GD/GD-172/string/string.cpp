#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define N 502
#define K 3005
using namespace std;
void read(int &x){
	char c=getchar();
	while(c<'0'||c>'9') c=getchar();
	x=0;
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return ;
}
int C,T,n,k,sx;
char s[N];
void write(int len,int x){
	for(int i=0;i<len;i++) putchar(((x>>i)&1)+48); putchar('\n'); 
}
int get(int x,int i){
	return (x>>i)&1;
}
bool check(int len,int x){
	bool flag=0;
	for(int i=0;i<len-n+1;i++){
		if(((x>>len-i-n)&((1<<n)-1))==sx){
			flag=1; break;
		}
	}
	if(!flag) return 0;
	int num=0;
	for(int i=0;i<len;i++){
		for(int j=0;j<n&&i+j<len;j++){
			if(get(x,i+j)<get(sx,j)){
				num+=len-i-j; break;
			}
			else if(get(x,i+j)>get(sx,j)) break;
			else if(j!=n-1) num++;
		}
	}
	return num==k;
}
void solve(){
	sx=0;
	for(int i=0;i<n;i++) sx|=(s[i]<<i);	
	for(int len=n;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			if(check(len,i)){
				write(len,i);
				return ;
			}
		}
	}
	printf("Impossible\n");
}
int f[K],g[K],a[N],cnt[N];
void solve2(){
	memset(f,0,sizeof(f)),memset(g,0,sizeof(g)),memset(cnt,0,sizeof(cnt));
	for(int i=1;i<n;i++) a[i]=i*(i+1)/2;
	a[n]=n;
	k-=a[n-1];
	if(k<0){
		printf("Impossible\n");
		return ;
	}
	f[0]=1;
	for(int i=n;i>=1;i--){
		for(int j=a[i];j<=k;j++){
			if(!f[j]&&f[j-a[i]]){
				f[j]=1,g[j]=i;
			}
		}
	}
//	for(int i=0;i<=k;i++) cout<<f[i]; cout<<endl;
	if(!f[k]){
		printf("Impossible\n");
		return ;		
	}
	int x=k;
	while(x){
		cnt[g[x]]++;
//		cout<<x<<" "<<a[g[x]]<<endl;
		x-=a[g[x]];
	}
//	cout<<x<<' '<<cnt[a[n]]<<" "<<k<<endl;
	for(int i=1;i<=n;i++) putchar('0');
	for(int i=1;i<=cnt[n];i++) putchar('0');
	bool flag=0;
	for(int i=n-1;i>=1;i--){
		while(cnt[i]){
			flag=1;
			putchar('1');
			for(int j=1;j<=i;j++) putchar('0');
			cnt[i]--;
		}
	}
	if(flag) putchar('1');
	putchar('\n');
}
signed main(){
	freopen("string2.in","r",stdin);
	freopen("string.out","w",stdout);
	read(C),read(T);
	while(T--){
		read(n),read(k);
		scanf("%s",s);
		for(int i=0;i<n;i++) s[i]^=48;
//		if(C<=3) solve();
//		else 
			solve2();
	}
	return 0;
} 
