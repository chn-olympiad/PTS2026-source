#include<bits/stdc++.h>
using namespace std;
#define N 204
#define M 3204
#define INF 0x66ccff
bool mbe;
int tid,T;
int n,k,m;
char c[M],d[M];
int sa[N],rk[N];
int cmps(int n,char *a,int m,char *b){
	// a<b: -1, a=b: 0, a>b: 1
	for(int i=1;i<=min(n,m);++i){
		if(a[i]<b[i])return -1;
		if(a[i]>b[i])return 1;
	}
	if(n==m)return 0;
	if(n<m)return -1;
	else return 1;
}
int lcp(int n,char *a,int m,char *b){
	// longest common prefix
	int res=0;
	for(int i=1;i<=min(n,m);++i){
		if(a[i]!=b[i])return res;
		++res;
	}
	return res;
}
inline bool cmp(int x,int y){
	return cmps(n-x+1,c+(x-1),n-y+1,c+(y-1))==-1;
}
int getrk(int l,char *d){
	for(int i=1;i<=n;++i)
		if(cmps(l,d,n-sa[i]+1,c+(sa[i]-1))==-1)
			return i-1;
	return n;
}
int ls[N],rs[N],L[N];
bitset<M> dp[M][N],ok[M];
bool chk(int m,char *s){
	bool ok=0;
	for(int i=1;i<=m-n+1;++i){
		bool f=1;
		for(int j=i;j<=i+n-1;++j)if(s[j]!=c[j-i+1])f=0;
		if(f){ok=1;break;}
	}
	if(!ok)return 0;
	int cnt=0;
	for(int i=1;i<=m;++i)for(int j=1;j<=m-i+1;++j)if(cmps(j,s+i-1,n,c)==-1)++cnt;
	return cnt==k;
}
string brute(int m){
	if(m<n)return "";
	static char s[24];
	for(int i=0;i<(1<<m);++i){
		for(int j=1;j<=m;++j)s[j]=((i>>(j-1))&1)+'0';
		if(chk(m,s)){
			string res="";
			for(int j=1;j<=m;++j)res+=s[j];
			return res;
		}
	}return "";
}
void work(){
	scanf("%d%d",&n,&k);m=n+k;
	scanf("%s",c+1);
	if(tid<=3){
		for(int i=1;i<=15;++i){
			string s=brute(i);
			if(s!=""){cout<<s<<endl;return;}
		}
		cout<<"Impossible"<<endl;
		return;
	}
	if(n==1&&c[1]=='0'){puts("Impossible");return;}
	for(int i=1;i<=n;++i)sa[i]=i;
	sort(sa+1,sa+n+1,cmp);
	for(int i=1;i<=n;++i)rk[sa[i]]=i;//,cerr<<sa[i]<<" ";cerr<<endl;
	for(int i=1;i<=n;++i){
		if(i==rk[1])L[i]=n-1;
		else L[i]=lcp(n-sa[i]+1,c+(sa[i]-1),n,c);
	}
	for(int i=0;i<=n;++i){
		int len;
		if(i==0)len=1;
		else len=1+n-sa[i]+1;
		for(int j=2;j<=len;++j)d[j]=c[sa[i]+j-2];
	//	for(int j=1;j<=len;++j)cerr<<d[j];cerr<<endl;
		d[1]='0';
		ls[i]=getrk(len,d);
		d[1]='1';
		rs[i]=getrk(len,d);
	}
	
	int ini=0;
	for(int i=1;i<=n;++i){
		if(i<rk[1])ini+=(n-sa[i]+1);
		else ini+=L[i];
	}
	if(ini>k){puts("Impossible");return;}
	
	
	//for(int i=0;i<=n;++i)cerr<<ls[i]<<" "<<rs[i]<<endl;
	for(int i=0;i<=m;++i)for(int j=0;j<=n;++j)dp[i][j]=0;
	int son;
	// length, sapos, cnt
	dp[0][0][0]=1;
	for(int i=0;i<=m;++i)for(int j=0;j<=n;++j){
		/*for(int k=0;k<=m;++k)if(dp[i][j][k]){
			son=ls[i];
			if(son<rk[1])dp[son][j+1][k+j+1]=1;
			else dp[son][j+1][k+L[son]]=1;
			son=rs[i];
			if(son<rk[1])dp[son][j+1][k+j+1]=1;
			else dp[son][j+1][k+L[son]]=1;
		}*/
		son=ls[j];
		if(son<rk[1])dp[i+1][son]|=(dp[i][j]<<(j+1));
		else dp[i+1][son]|=(dp[i][j]<<L[son]);
		son=rs[j];
		if(son<rk[1])dp[i+1][son]|=(dp[i][j]<<(j+1));
		else dp[i+1][son]|=(dp[i][j]<<L[son]);
		//cerr<<"#"<<i<<","<<j<<endl;
		//for(int l=0;l<=k;++l)cerr<<dp[i][j][l];
		//cerr<<endl;
	}
	for(int i=0;i<=m;++i){
		ok[i]=0;
		for(int j=0;j<=n;++j)ok[i]|=dp[i][j];
	}
	
	for(int i=n;i<=m;++i)for(int j=0;j<=n;++j)dp[i][j]=0;
	for(int i=0;n+i<=m;++i)for(int j=0;ini+j<=m;++j)if(ok[i][j])
		dp[n+i][rk[1]][ini+j]=1;
	for(int i=n;i<=m;++i)for(int j=0;j<=n;++j){
		/*for(int k=0;k<=m;++k)if(dp[i][j][k]){
			son=ls[i];
			if(son<rk[1])dp[son][j+1][k+j+1]=1;
			else dp[son][j+1][k+L[son]]=1;
			son=rs[i];
			if(son<rk[1])dp[son][j+1][k+j+1]=1;
			else dp[son][j+1][k+L[son]]=1;
		}*/
		son=ls[i];
		if(son<rk[1])dp[son][j+1]|=(dp[i][j]<<(j+1));
		else dp[son][j+1]|=(dp[i][j]<<L[son]);
		son=rs[i];
		if(son<rk[1])dp[son][j+1]|=(dp[i][j]<<(j+1));
		else dp[son][j+1]|=(dp[i][j]<<L[son]);
	}
	
	for(int i=n;i<=m;++i)for(int j=0;j<=n;++j)if(dp[i][j][k]){printf("%d\n",i);return;}
	//for(int i=0;)
}
bool med;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	cerr<<(&med-&mbe)/1048576.<<endl;
	scanf("%d%d",&tid,&T);
	while(T--)work();
	return 0;
}


// yuan jin sheng  zai xiang jian
// xiao rong ni mei jian bei qi shuang xue
