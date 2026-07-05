#include<bits/stdc++.h>
using namespace std;
#define int long long
#define R read()
int R{
	int flag=1;
	int re=0;
	char c;
	while (1){
		c=getchar();
		if ('-'==c or '0'<=c and c<='9')	break;
	}
	if (c=='-')	flag=-1,c='0';
	while (1){
		re=re*10+c-'0';
		c=getchar();
		if ('-'==c or '0'<=c and c<='9')	;
		else	return re*flag;
	}
}
const int mod=998244353;
int ksm(int x,int y){
	int re=1;
	while (y){
		if (y%2)	re=(re*x)%mod;
		x=(x*x)%mod;
		y>>=1;
	}
	return re;
}
int a,b;
bool flag;
int gcd(int x,int y){
	if (y==0){
		a=1,b=0;
		return x;
	}
	if (y>x)	swap(x,y);
	int g=gcd(y,x%y) ;
//	if (x%y==0)	return g;
//	cout<<a<<" "<<b<<" "<<x<<" "<<y<<" ";
	a=a-b*(x/y);
	swap(a,b);
//	cout<<a<<" "<<b<<"\n";
	return g;
}
int mod_(int x,int y){
	if (mod%y==1){
		return (-((mod/y)*x)%mod+mod)%mod;
	}
	gcd(mod,y);
//	cout<<x<<" "<<y<<" "<<(((b+mod)%mod)*x)%mod<<"\n";
	return (((b+mod)%mod)*x)%mod;
}
const int N=5050;
int n;
int ans[N];
struct edge{
	int nxt,to;
}e[N<<1];
int cnt,head[N];
int son[N],ceng[N],sss[N];
void addedge(int x,int y){
	e[++cnt]={head[x],y};
	head[x]=cnt;
}
void dfss(int x,int f){
	int maxx=0;
	for (int i=head[x];i;i=e[i].nxt){
		if (f!=e[i].to){
			dfss(e[i].to,x);
			maxx=max(maxx,ceng[e[i].to]);
			sss[x]+=sss[e[i].to];
		}
	}
	sss[x]++;
	ceng[x]=maxx+1;
}
void dfs(int x,int f){
	int v=0;
	for (int i=head[x];i;i=e[i].nxt)
		if (e[i].to!=f)
			v+=ceng[e[i].to];
	for (int i=head[x];i;i=e[i].nxt)
		if (e[i].to!=f)
			ans[e[i].to]=ans[x]+mod_(v-ceng[e[i].to],v),dfs(e[i].to,x);
}
signed main(){
	//
	freopen("recollecter.in","r",stdin);
	freopen("recollecter.out","w",stdout);
//	cout<<mod_(2,5)<<" "<<mod_(2,6)<<" "<<mod_(22,30);
	int c=R,t=R;
	while (t--){
		n=R;
		cnt=0;
		memset(head,0,sizeof(head));
		memset(ceng,0,sizeof(ceng));
		memset(ans,0,sizeof(ans));
		memset(sss,0,sizeof(sss));
		for (int i=2;i<=n;i++){
			int x=R,y=R;
			addedge(x,y);
			addedge(y,x);
		}
		dfss(1,0);
		dfs(1,0);
		int answer=0;
		for (int i=1;i<=n;i++)	answer+=ans[i];
		cout<<answer%mod<<"\n";
	}
}
//11 กิ10x (mod 998244353) - > 10x + 998244353y = 1

//a
