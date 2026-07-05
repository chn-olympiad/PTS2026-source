#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int n,a[N];string s;
int ans,anss[N];
int C,T,k;
void ppp(int x){
	int op=0;
	for(int i=1;i<=x;++i){
		int opp=1;
		for(int j=1;j<=n;++j)
			if(a[i+j-1]!=s[j]-'0'){
				opp=0;break;
			}
		if(opp){
			op=1;break;
		}
	}
	if(!op)return ;
	// cout<<a[1]<<' '<<x<<' '<<op<<"?\n";
	int sum=0;
	for(int i=1;i<=x;++i){
		for(int j=1;j<=n;++j){
			if(a[i+j-1]>s[j]-'0')break;
			if(a[i+j-1]<s[j]-'0'){
				sum+=x-i-j+2;
				break;
			}
			if(j!=n)++sum;
		}
	}
	if(sum!=k)return ;
	ans=x;
	for(int i=1;i<=x;++i)
	anss[i]=a[i];
}
void dfs(int x){
	ppp(x-1);
	if(x==16||x-1>=ans)return ;
	a[x]=0;
	dfs(x+1);
	a[x]=1;
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3){
			s=" "+s;ans=101;
			dfs(1);
			if(ans!=101){
				for(int i=1;i<=ans;++i)
				cout<<anss[i];cout<<'\n';
			}else cout<<"Impossible\n";
			continue;
		}
		if(C>6){
			cout<<"Impossible\n";
			continue;
		}
		for(int i=1;i<=n;++i)cout<<0;
		int cnt=n*(n-1)/2;
		for(int i=1;i<=1000;++i)
		if(cnt+n<=k)cout<<0,cnt+=n;
		if(cnt<=k){
			cout<<1;
			for(int i=1;i<=n;++i)
			if(cnt+i<=k)cout<<0;
			else break;
		}
			cout<<'\n';
	}
}