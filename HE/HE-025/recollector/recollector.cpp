#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=5010,MOD=998244353;
int n,T,c;
struct node{
	int v,ne;
}e[N*2];
int h[N],idx=1;
void add(int a,int b){
	e[++idx]={b,h[a]};
	h[a]=idx;
}
inline long long gcd(long long a,long long b){
	if(!b) return a;
	return gcd(b,a%b);
}//checked
struct fs{
	ll fz,fm;
	void easi(){
		fz%=MOD;
		ll g=gcd(fz,fm);
		fz/=g,fm/=g;
		if(fm<0) fz*=-1,fm*=-1;
	}
	void pt(){
		if(fm==0) return;
		easi();
		cout<<fz;
		if(fm!=1)
			cout<<'/'<<fm;
		cout<<' ';
	}
	fs rem(){
		
		return {fz%fm,fm};
	}
};
fs operator + (fs f1,fs f2){
	fs ret={1,1};
	ll g=gcd(f1.fm,f2.fm);
	ll m=f1.fm/g*f2.fm;
	f1.fz*=(m/f1.fm),f2.fz*=(m/f2.fm);
	f1.fm=f2.fm=m;
	ret.fm=m,ret.fz=f1.fz+f2.fz;
	ret.easi();
	return ret;
}
fs operator + (fs f1,int x){
	fs f2={x,1};
	return f1+f2;
}
fs operator - (fs f1,fs f2){
	fs f3={-f2.fz,f2.fm};
	return f1+f3;
}
fs operator - (fs f1,int x){
	fs f3={x,1};
	return f1-f3;
}
fs operator - (int x,fs f1){
	fs f2={x,1};
	return f2-f1;
}
fs operator * (fs f1,fs f2){
	fs ans={f1.fz*f2.fz,f1.fm*f2.fm};
	ans.easi();
	return ans;
}
fs operator * (fs f1,int x){
	fs f2={x,1};
	return f1*f2;
} 
fs operator / (fs f1,fs f2){
	fs f3={f2.fm,f2.fz};
	return f1*f3;
}
fs operator / (fs f1,int x){
	fs f2={x,1};
	return f1/f2;
}

fs p[N];
fs leng[N];
fs ans={0,1};
inline void dfs(int u,int fa){
	
	leng[u]={1,1};p[u]={1,1};
	fs sum={0,1};int tot=0;//总长度和儿子数量 
	for(int i=h[u];i;i=e[i].ne){
		
		int v=e[i].v;
		if(v==fa) continue;
		dfs(v,u);
		tot++;
		sum=sum+leng[v];
	} //get length[v]
	if(tot==0) {
		leng[u]={1,1};
		return;
	}
	if(tot==1){
		int v=e[h[u]].v;
		p[v]={1,1};
		leng[u]=leng[v]+1;
		return;
	}//get length[u]
	//get p, p=(leng)/sum
	leng[u]={0,1};
	for(int i=h[u];i;i=e[i].ne){
		int v=e[i].v;
		if(v==fa) continue;
		p[v]=leng[v]/sum;
		p[v].easi();
		leng[u]=leng[u]+(leng[v]+1)*p[v];
		
		
		//test
		
//		cout<<v<<"	";
//		leng[v].pt();
//		p[v].pt();
//		cout<<"\n";
	}
	
	//test
	
	return;
}//checked
int vis[N],cnt=0;
fs calc[N];
fs sum={0,1};
inline void dfs3(int now,int tot,fs P){//calc ans for one node
	int u=vis[now];
//	printf("vis[%d]=%d\n",now,u);
	if(now>cnt) {
		sum=sum+P*tot;
//		printf("tot=%d P=",tot);
//		P.pt();
//		printf("\n");
//		printf("(");
//		P.pt();
//		printf(")*%d+",tot);
		return;
	}
	if(P.fz==0) return;
	fs ret={0,1};
	//if this node is heavy:
	dfs3(now+1,tot,P*p[u]);
	//else if this node is light
	dfs3(now+1,tot+1,P*(1-p[u]));
	
	return;
}
fs dp[N];
inline void dfs4(){//calc ans for one node
	sum={0,1};	
	for(int i=2;i<=cnt;i++) dp[i]={1,1};
	for(int i=2;i<=cnt;i++){
		for(int j=0;j<=i;j++){
			if(j==0) dp[j]=dp[j]*p[vis[i]];
//			else dp[j]=dp[j]*(1-p[vis[i]])+dp[j-1]*p[vis[i]];
		}
	}
//	for(int i=0;i<=cnt;i++) sum=sum+dp[i];
//	//if this node is heavy:
//	dfs3(now+1,tot,P*p[u]);
//	//else if this node is light
//	dfs3(now+1,tot+1,P*(1-p[u]));
	
	return;
}
inline fs dfs2(int u,int fa){//get ans
	vis[++cnt]=u;
	calc[u]={0,1};
	//calc
//	printf("now calc:%d\n",u);
	sum={0,1};
	dfs3(1,0,{1,1});
//	dfs4();
//	printf(" =");sum.pt();cout<<"\n";
	calc[u]=calc[u]+sum;
	
	ans=ans+calc[u];
	for(int i=h[u];i;i=e[i].ne){
		int v=e[i].v;
		if(v==fa) continue;
		dfs2(v,u);
	}
	vis[cnt--]=0;
}
void reset(){
	for(int i=1;i<=n+1;i++){
		e[i]={0,0};
		h[i]=0;
	}
	idx=1;
	ans={0,1};
}
void pt(){
//	for(int i=1;i<=n;i++){//children
//		cout<<i<<"	";
//		for(int j=h[i];j;j=e[j].ne){
//			int v=e[j].v;
//			cout<<v<<' ';
//		}
//		cout<<endl;
//	}
	for(int i=1;i<=n;i++){//length and p
		cout<<i<<"	";
		leng[i].pt();
		p[i].pt();
		cout<<endl;
	}
	
	return;
}
void ptcalc(){
	for(int i=1;i<=n;i++){
		cout<<i<<"	";
		if(calc[i].fm) calc[i].pt();
		cout<<endl;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		reset();
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			add(u,v);add(v,u);
		}
//		pt();
		dfs(1,0);
//		pt();
		dfs2(1,0);
//		ptcalc();
		ans.pt();
		cout<<endl;
//		fs fans=ans.rem()*MOD;
//		int t=(fans.fz/fans.fm)%MOD;;
//		fans.pt();
//		cout<<t%MOD;
	}
	
//	cout<<1;
	
	return 0;
} 
