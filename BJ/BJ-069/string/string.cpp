#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void chkmx(T &x,const T y){if(x<y)x=y;}
template<typename T>
void chkmn(T &x,const T y){if(y<x)x=y;}
#define pu push_back
#define rsz resize
const int N=205,K=6005;
char in[N];
int c[N],n,k;

namespace work1{
int s[N];
vector<string> val;
int pd(int L){
	int cnt=0,f=0; string x,y;
	x.clear();
	for(int i=1;i<=n;i++) x=x+(c[i]?"1":"0");
	for(int i=1;i<=L;i++){
		y.clear();
		for(int j=i;j<=L;j++){
			y=y+(s[j]?"1":"0");
			if(y<x) ++cnt;
			if(x==y) f=1;
		}
	}
	return f&&(cnt==k);
}
int Dfs(int lim,int x){
	if(x>lim){
		return pd(lim);
	}
	s[x]=0;
	if(Dfs(lim,x+1)) return 1;
	s[x]=1;
	return Dfs(lim,x+1);
}
void work(){
	int f=0;
	for(int i=n;i<=15;i++){
		if(Dfs(i,1)){f=i;break;}
	}
	if(f==0) printf("Impossible");
	else for(int i=1;i<=f;i++) printf("%d",s[i]);
	printf("\n");
}
}

const int INF=N*K;
namespace work2{
int dp[K],len[K],f[K];
int F(int x){return x*(x+1)/2;}
void work(){
	// for(int i=0;i<N;i++) for(int j=0;j<K;j++) dp[i][j]=N*K;
	for(int j=0;j<K;j++) dp[j]=N*K,f[j]=0;
	// if(F(n)>k){printf("Impossible\n");return;}
	int Fn=F(n)-1;
	for(int i=0;Fn+(n-1)*i<=k;i++) dp[Fn+(n-1)*i]=n+i;
	for(int i=1;i<n;i++)
		for(int j=F(i);j<=k;j++) chkmn(dp[j],dp[j-F(i)]+i+1);
	if(dp[k]==INF){printf("Impossible\n");return;}
	f[k]=1;
	for(int i=k-1;i>=Fn;i--){
		for(int j=1;j<n;j++){
			int nxt=i+F(j);
			if(nxt<=k&&f[nxt]&&dp[nxt]==dp[i]+j+1){
				len[i]=j;f[i]=1;
			}
		}
	}
	for(int i=0;Fn+(n-1)*i<=k;i++){
		int now=Fn+(n-1)*i;
		if(f[now]){
			for(int j=1;j<=n+i;j++) printf("%d",0);
			while(now!=k){
				printf("%d",1);
				for(int j=1;j<=len[now];j++) printf("%d",0);
				now=now+F(len[now]);
			}
			printf("\n");
			break;
		}
	}
}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int Tid,T;scanf("%d%d",&Tid,&T);
	while(T--){
		scanf("%d%d%s",&n,&k,in);
		for(int i=1;i<=n;i++) c[i]=in[i-1]-'0';
		if(Tid<=3) work1::work();
		else if(Tid<=6) work2::work();
	}
	return 0;
}