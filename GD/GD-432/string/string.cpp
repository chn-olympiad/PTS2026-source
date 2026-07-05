#include<bits/stdc++.h>
using namespace std;
template<typename T> void read(T &x){
	T w=1;
	x=0;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') w=-1;
		c=getchar();
	}
	while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	x*=w;
}
template<typename T> void write(T x){
	if(x<0) putchar('-'),x=(~x)+1;
	if(x>9) write(x/10);
	putchar(x%10^48);
}
typedef long long ll;
const int N=210,base=998204917,mod=1e9+9;
int t[2];
char s[N],ans[N*N];
int n,k;
int h[N*N]; 
bool fl;
int _p[N*N];
int ds,sum;
bool chk1(int l,int r){
	for(int i=l;i<=r;i++){
		if(ans[i]<s[i-l+1]) return 1;
		if(ans[i]>s[i-l+1]) return 0;
	}
	return (r-l+1)<n;
}
int ges(int l,int r){
	return 1ll*((h[r]-1ll*h[l-1]*_p[r-l+1]%mod)%mod+mod)%mod;
}
void dfs(int pos,int len){
	if(fl) return ;
	if(pos==0){
		h[0]=0;
		for(int i=1;i<=len;i++) h[i]=(1ll*h[i-1]*base%mod+t[ans[i]-'0'])%mod;
		bool op=0;
		for(int i=n;i<=len;i++){
			if(ges(i-n+1,i)==sum){
				op=1;
//				cout<<ans[i]<<" "<<sum<<"\n";
//				cout<<i-n+1<<" "<<i<<"\n";
				break;
			}
		}
		if(!op) return ;
		int ok=0;
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++) if(chk1(i,j)) ok++;
		}
		if(ok==k) fl=1;
		return ;
	}
	ans[pos]='0';
	dfs(pos-1,len);
	if(fl) return ;
	ans[pos]='1';
	dfs(pos-1,len);
	if(fl) return ;
}
void solve(){
	fl=0;
	sum=0;
	for(int i=1;i<=n;i++){
		sum=(1ll*sum*base%mod+t[s[i]-'0'])%mod;
//		cout<<s[i]-'0'<<" "<<t[s[i]-'0']<<"\n";
	}
	for(int i=n;i<=15;i++){
		dfs(i,i);
		if(fl){
			for(int j=1;j<=i;j++) putchar(ans[j]);
			putchar('\n');
			return ;
		}
	}
	puts("Impossible");
	return ;
}
void solve2(){
	int sum=n*(n-1)/2;
	if(sum>k){
		puts("Impossible");
		return ;
	}
	k-=sum;
	int pos=n,cnt=n-1;
	for(int i=1;i<=n;i++) ans[i]='0';
	while(k>0){
		if(cnt>k) ans[++pos]='1',cnt=1;
		k-=cnt,ans[++pos]='0';
		if(cnt<n-1) cnt++;
	}
	for(int i=pos;i>=1;i--) putchar(ans[i]);
	putchar('\n');
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	_p[0]=1;
	for(int i=1;i<=40000;i++) _p[i]=1ll*_p[i-1]*base%mod;
	t[0]=193,t[1]=231;
	read(c),read(T);
	while(T--){
		read(n),read(k);
		scanf("%s",s+1);
		if(0<=c&&c<=3) solve();
		else if(0<=c&&c<=6) solve2();
//		else if(7<=c&&c<=9) solve3();
	}
	return 0;
}

