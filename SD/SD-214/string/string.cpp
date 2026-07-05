#include<bits/stdc++.h>
using namespace std;
const int N=50,M=5010,inf=1e9;
int c,T,n,k,a[N];
char x;
namespace sub1{
	string ans;
	inline bool chk(string s){
		int m=s.size(),flg=0;
		string t;
		for(int i=0;i+n<=m;i++){
			int ok=1;
			for(int j=0;j<n;j++)ok&=((s[i+j]^48)==a[j+1]);
			flg|=ok;
			if(ok)t=s.substr(i,n);
		}
		if(!flg)return 0;
		int cnt=0;
		for(int i=0;i<m;i++)for(int j=i;j<m;j++)cnt+=(s.substr(i,j-i+1)<t);
		return(cnt==k);
	}
	inline bool get(int m){
		string s;
		for(int i=0;i<m;i++)s+=" ";
		for(int i=0;i<(1<<m);i++){
			for(int j=0;j<m;j++){
				if((i>>j)&1)s[j]='1';
				else s[j]='0'; 
			}
			if(chk(s))return ans=s,1;
		}
		return 0;
	} 
	void solve(){
		for(int i=n;i<=15;i++)if(get(i))return cout<<ans<<"\n",void();
		cout<<"Impossible\n";
	}
}
namespace sub2{
	int m,f[M],pre[M],val[M];
	void work(int u){
		if(!u)return;
		if(u==pre[u]){
			cout<<1;
			for(int j=1;j<=val[u];j++)cout<<0;
			return;
		}
		work(pre[u]),work(u-pre[u]);
	}
	void solve(){
		if(n==1){
			if(k)cout<<"Impossible\n";
			else cout<<"0\n";
			return;
		}
		for(int i=1;i<=k;i++)f[i]=inf,pre[i]=i;
		for(int i=1;;i++){
			int x;
			if(i<n)x=i*(i+1)/2;
			else x=(n-1)*(i+i-n+2)/2;
			if(x>k)break;
			f[x]=i+1,val[x]=i;
		}
		for(int i=1;i<=k;i++)
			for(int j=1;j<i;j++)
				if(f[j]+f[i-j]<f[i])
					f[i]=f[j]+f[i-j],pre[i]=j;
		int ans=inf,pos=0,u=0;
		for(int i=n;;i++){
			int x=(n-1)*(i+i-n+2)/2;
			if(x>k)break;
			if(i+f[k-x]<ans)ans=i+f[k-x],pos=i,u=k-x;
		}
		if(ans==inf){
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<=pos;i++)cout<<0;
		work(u);
		cout<<"\n";
	}
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++)cin>>x,a[i]=x^48;
		c=6;
		if(c<=3)sub1::solve();
		else if(c<=6)sub2::solve();
		else cout<<"Impossible\n";
	}
	return 0;
}
