
#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int maxn=5e3+10;
const int mod=998244353;
inline ll qpow(ll x,ll y){
	ll r=1;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return r;
}
int n,m,k,a[maxn],c;
int b[maxn],f[maxn],v[maxn],pre[maxn],cnt[maxn],prec[maxn],g[maxn];
inline bool check(int len){
	int tot=0;
	bool f=0;
	for(int i=0;i<len;i++){
		for(int j=i;j<len;j++){
			if(a[j]<b[j-i]){tot+=len-j;break;}
			if(a[j]>b[j-i]) break;
			if(j-i>=n-1){f=1;break;}
			tot++;
		}
	}
	return (tot==k)&&f;
}
inline void sol(){
	cin>>n>>k;
	for(int i=0;i<n;i++){
		char ch;cin>>ch;
		b[i]=ch=='1';
	}
	if(c>3){
		m=0;
		for(int len=1;len<=k;len++){
			int tot=0;
			for(int i=1;i<min(n,len+1);i++) tot+=len-i+1;
			v[++m]=tot;cnt[m]=len;
		}
		memset(f,0,sizeof(f));
		memset(g,0x3f,sizeof(g));
		f[0]=1;g[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=m;j;j--){
				if(v[j]<=i){
					if(f[i-v[j]]){
						f[i]=1;
						if(cnt[j]+1+g[i-v[j]]<=g[i])
							pre[i]=i-v[j],prec[i]=cnt[j],g[i]=cnt[j]+1+g[i-v[j]];
					}
				}
			}
		}
		if(f[k]){
			int tot=0;
			int x=k;
			while(x){
				for(int i=1;i<=prec[x];i++)
					a[++tot]=0;
				a[++tot]=1;
				x=pre[x];
			}
			int cur=0,mx=0;
			for(int i=1;i<tot;i++){
				if(!a[i]) cur++;
				else cur=0;
				mx=max(mx,cur);
			}
			if(mx>=n){
				for(int i=1;i<tot;i++) cout<<a[i];cout<<endl;
			}
			else cout<<"Impossible"<<endl;
		}
		else cout<<"Impossible"<<endl;
		return;
	}
	for(int len=1;len<=15;len++){
		for(int i=0;i<1<<len;i++){
			for(int j=0;j<len;j++) a[j]=i>>j&1;
			if(check(len)){
				for(int j=0;j<len;j++) cout<<a[j];cout<<endl;
				return;
			}
		}
	}	cout<<"Impossible"<<endl;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;cin>>c>>t;
	while(t--) sol();
	return 0;
}
