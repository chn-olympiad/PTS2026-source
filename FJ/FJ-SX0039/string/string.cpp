#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
inline void dd(int &ss){
	ss=0;int ff=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') ff=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') ss=ss*10+ch-'0',ch=getchar();
	ss*=ff;
}
const int N=205,inf=1e9;
int cc,TT,n,k,ans,h[N],a[N],c[N],f[3005],g[3005],pr[3005];
char s[N];
bool ppp(int l,int r){
	for(int i=l;i<=r;++i){
		if(c[i]==a[i-l+1]) continue;
		return c[i]<a[i-l+1];
	}
	return r-l+1<n;
}
bool check(int len){
	int yu=0;
	if(len<n) return 0;
	for(int l=1;l<=len;++l){
		int r=l+n-1,fl=1;
		for(int k=l;k<=r;++k)
			if(c[k]!=a[k-l+1]){
				fl=0;
				break;
			}
		yu|=fl;
	}
	if(!yu) return 0;
	int tot=0;
	for(int l=1;l<=len;++l)
		for(int r=l;r<=len;++r)
			if(ppp(l,r)) ++tot;
	return tot==k;
}
void dfs(int x){
	if(x>15) return ;
	if(check(x-1)){
		if(x-1<ans||!ans){
			ans=x-1;
			for(int i=1;i<=x-1;++i) h[i]=c[i];
		}
		return ;
	}
	c[x]=0;
	dfs(x+1);
	c[x]=1;
	dfs(x+1);
}
void solve1(){
	ans=0;
	dfs(1);
	if(!ans) return printf("Impossible\n"),void();
	for(int i=1;i<=ans;++i) printf("%d",h[i]);
	printf("\n");
}
void solve2(){
	if(n==1) return printf("Impossible\n"),void();
	for(int i=1;i<n;++i) f[i]=i*(i+1)/2;
	int tot=0;
	for(int i=n;;++i){
		f[i]=f[i-1]+n-1,tot=i;
		if(f[i]>k) break;
	}
	--tot;
	g[0]=0;
	for(int i=1;i<=k;++i) g[i]=inf,pr[i]=0;
	for(int i=n;i<=tot;++i) g[f[i]]=i,pr[f[i]]=0;
	for(int i=1;i<=k;++i){
		if(g[i]==inf) continue;
		for(int j=1;j<=tot&&i+f[j]<=k;++j){
			if(g[i+f[j]]>g[i]+j+1){
				g[i+f[j]]=g[i]+j+1,pr[i+f[j]]=i;
			}
		}
	}
	if(g[k]==inf) return printf("Impossible\n"),void();
	int x=k,cnt=0;
	while(x){
		int y=pr[x];
		for(int i=1;i<=g[x]-g[y]-1;++i) h[++cnt]=0;
		h[++cnt]=1;
		x=y;
	}
	h[cnt]=0;
	for(int i=1;i<=cnt;++i) printf("%d",h[i]);
	printf("\n");
}
void solve3(){

}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	dd(cc),dd(TT);
	while(TT--){
		dd(n),dd(k);
		scanf("%s",s+1);
		for(int i=1;i<=n;++i) a[i]=s[i]-'0';
		if(cc<=3){
			solve1();
			continue;
		}
		if(cc<=6){
			solve2();
			continue;
		}
		if(cc<=9){
			solve3();
			continue;
		}
		printf("Impossible\n");
	}
}