#include<bits/stdc++.h>
using namespace std;
template<typename T>
inline void read(T &x){
	x=0;
	int f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	x*=f;
	return;
}
template<typename T>
inline void write(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0'); 
}
typedef long long ll;
typedef pair<int,int> PII;
const int N=2e2+5;
const int M=3e3+5;
const int mod=998244353;
int c,n,k,s[N],t[N],f[M][M],g[M][M][2];
char S[N];
bool cmp(int l,int r){
	for(int i=l;i<=r;i++)
		if(s[i-l]>t[i]) return true;
		else if(s[i-l]<t[i]) return false;
	return r-l+1<n;
}
void solve(){
	read(n);read(k);scanf("%s",S);
	for(int i=0;i<n;i++) s[i]=S[i]-'0';
	if(c<=3){
		int len=n;
		while(len<=15){
			int S=(1<<len)-1;
			for(int i=0;i<=S;i++){
				for(int j=0;j<len;j++) t[j]=((i>>j)&1);
				bool fl=false;
				for(int j=0;j<len;j++){
					int cur=0;
					while(cur<n&&s[cur]==t[j+cur]) ++cur;
					fl|=(cur==n);
				}
				if(!fl) continue;
				int cnt=0;
				for(int j=0;j<len;j++)
					for(int k=j;k<len;k++)
						cnt+=cmp(j,k);
//				cout<<i<<' '<<cnt<<'\n';
				if(cnt!=k) continue;
				for(int j=0;j<len;j++) putchar('0'+t[j]);
				putchar('\n');
				return;
			}
			++len;
		}
		puts("Impossible");
	}
	else if(c<=6){
		if(n*(n+1)/2-1>k) puts("Impossible");
		else{
			int lst=n,len=0,cnt=n*(n+1)/2-1;
			for(int i=0;i<=k;i++)
				for(int j=0;j<=k;j++) 
					f[i][j]=k+1;
			f[cnt][n]=n;
			for(int i=cnt+1;i<=k;i++){
				for(int j=1;j<=i;j++){
					int del=min(n-1,j);
					f[i][j]=f[i-del][j-1]+1;
				}
				f[i][0]=f[i][1]+1;
				for(int j=1;j<=i;j++)
					if(f[i][j]<f[i][0])
						f[i][0]=f[i][j]+1;
			}
			int cur=k;
			while(cur){
				int ans=0;
				for(int i=1;i<=cur;i++) 
					if(f[cur][i]<f[cur][ans]) ans=i;
//				cout<<ans<<' '<<cur<<'\n';
				int del=0;
				for(int i=1;i<=ans;i++) t[++len]=0,del+=min(n-1,i);
				cur-=del;
				t[++len]=1;
			}
			for(int i=len-1;i>=1;i--) putchar('0'+t[i]);
			putchar('\n');
		}
	}
	else if(c<=9){
		if(n*(n+1)/2-1>k) puts("Impossible");
		else printf("%s",S);
	}
	else printf("%s",S);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T=1;
	read(c);read(T);
	while(T--) solve();
	return 0;
}
