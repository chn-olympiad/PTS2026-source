#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,Mod=998244353; 
struct frac{
	int fm=1,fz=0;
	void simple(){
		int num=__gcd(fm,fz);
		fm/=num;
		fz/=num;
	}
}l[N],f[N];
vector<int> v[N]; 
int n;
int pow(int a,int b=Mod-2){
	if(b==1)return a;
	int num=pow(a,b/2);
	if(b%2) return (num*num%Mod)*a%Mod;
	else    return (num*num%Mod); 
}
frac operator +(const frac a,const frac b){
	frac ans;
	ans.fm=a.fm*b.fm;
	ans.fz=a.fz*b.fm+a.fm*b.fz;
	ans.simple();
	return ans;
}
frac operator -(const frac a,const frac b){
	frac ans;
	ans.fm=a.fm*b.fm;
	ans.fz=a.fz*b.fm-a.fm*b.fz;
	ans.simple();
	return ans;
}
frac operator *(const frac a,const frac b){
	frac ans;
	ans.fm=a.fm*b.fm;
	ans.fz=a.fz*b.fz;
	ans.simple();
	return ans;
}
frac operator /(const frac a,const frac b){
	frac ans;
	ans.fm=a.fm*b.fz;
	ans.fz=a.fz*b.fm;
	ans.simple();
	return ans;
}
void print(frac num){
	cout<<num.fz*pow(num.fm)%Mod<<'\n'; 
}
void dfs(int p,int fa){
	frac sum; 
	for(int nxt:v[p])
		if(nxt!=fa){
			dfs(nxt,p);
			sum=sum+l[nxt];
		}
	for(int nxt:v[p])
		if(nxt!=fa){
			f[nxt]=l[nxt]/sum;
			l[p]=l[p]+f[nxt]*l[nxt];
		}
	l[p].fz+=l[p].fm;
}						
void dfs2(int p,int fa){
	for(int nxt:v[p]){ 
		if(nxt!=fa){
			f[nxt].fz=f[nxt].fm-f[nxt].fz;
			f[nxt]=f[nxt]+f[p];
			f[nxt].fz%=f[nxt].fm*Mod;
			dfs2(nxt,p);
		}
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		v[i].clear();
		f[i].fm=1;
		f[i].fz=0;
		l[i].fm=1;
		l[i].fz=0; 
	}
	for(int i=1;i<n;i++){
		int s,e;
		cin>>s>>e;
		v[s].push_back(e);
		v[e].push_back(s);
	}
	dfs(1,0);
	dfs2(1,0);
	frac ans;
	for(int i=1;i<=n;i++)ans=ans+f[i];
	print(ans);
}
signed main(){
    ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0); 
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=t;i++){
		solve();
	}
    return 0;
}

