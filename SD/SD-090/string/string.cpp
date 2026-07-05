#include<bits/stdc++.h>
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
template <typename ty>
inline void read(ty &x) {
	x=0; bool f=0; char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-') f=1;
		c=getchar();
	}
	while(c>='0'&&c<='9') {
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	if(f) x=-x;
}
template <typename ty,typename ...T>
inline void read(ty &x,T &...te) {
	read(x); read(te...);
}
const int N=205;
int c,T;
namespace Subtask1{
char s0[N];
void solve() {
	int n,k;
	read(n,k);
	scanf("%s",s0+1);
	for(int len=n;len<=15;len++) {
		for(int S=0;S<1<<len;S++) {
			bool flag=false;
			for(int l=1;l<=len-n+1;l++) {
				bool issa=true;
				for(int j=1;j<=n;j++) 
					if((S>>(l+j-1)-1&1)!=s0[j]-'0') {
						issa=false;
						break;
					}
				if(issa) flag=true;
			}
			if(!flag) continue;
			string ss="";
			for(int i=1;i<=n;i++) ss+=s0[i];
			int cnt=0;
			for(int i=1;i<=len;i++) {
				string tt="";
				for(int j=i;j<=len;j++) {
					tt+='0'+(S>>j-1&1);
					if(tt<ss) cnt++;
				}
			}
			if(cnt==k) {
				for(int i=1;i<=len;i++) 
					printf("%d",S>>i-1&1); puts("");
				return;
			}
		}
	}
	puts("Impossible");
}
}
namespace Subtask2{
char s0[N];
PII f[2005];
int val[2005];
void dfs(int x) {
	if(f[x].se!=-1) {
		dfs(x-val[f[x].se]); 
		if(x-val[f[x].se]) printf("1");
	}
	for(int i=1;i<=f[x].se;i++) printf("0");
}
void solve() {
	memset(f,0x3f,sizeof(f));
	int n,k;
	read(n,k);
	scanf("%s",s0+1);
	for(int i=1;i<=k;i++) {
		val[i]=0;
		for(int j=1;j<=i;j++) 
			val[i]+=min(i-j+1,n-1);
	}
	f[0]={0,-1};
	for(int i=k;i>=1;i--) if(val[i]){
		for(int j=0;j<=k;j++) 
			if(j||i>=n) {
				if(j+val[i]<=k) 
					f[j+val[i]]=min(f[j+val[i]],(PII){f[j].fir+i+1,i});
			}
	}
	if(f[k].fir<0x3f3f3f3f) {
		dfs(k);
		puts("");
	}else puts("Impossible");
}
}
void solve() {
	if(1<=c&&c<=3) Subtask1::solve(); 
	else if(4<=c&&c<=6) Subtask2::solve();
	else puts("Impossible");
} 
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c,T);
	while(T--)
		solve();
	return 0;
}

