//SN-0011 liuyuhe fengdong B1-18
#include<bits/stdc++.h>
using namespace std;
const int N=205,K=3005;
int c,t,n,k,a[N],b[N],f[K],ls[K],ans;
string s;
inline void check(int m){
	int re=0,cc=0;
	for(int i=1;i<=m;i++)
		for(int j=i;j<=m;j++){
			int fl=(j-i+1<n),flg=(j-i+1==n);
			for(int l=i;l<=j;l++) if(a[l]!=s[l-i]-'0'){
				fl=(a[l]<s[l-i]-'0'),flg=0;
				break;
			}
			re+=fl,cc+=flg;
		}
	if(re==k&&cc){
		ans=m;
		for(int i=1;i<=m;i++) b[i]=a[i];
	}
}
inline void dfs(int x){
	if(x>n) check(x-1);
	if(x>min(ans,15)) return;
	a[x]=0,dfs(x+1);
	a[x]=1,dfs(x+1);
}
inline void dfsans(int x){
	if(x==0) return;
	int i=ls[x],num;
	if(i<n) num=i*(i+1)/2;
	else num=(n-1)*(i+i-n+2)/2;
	dfsans(x-num);
	if(x-num) cout<<1;
	for(int j=1;j<=i;j++) cout<<0;
}
inline void solve(){
	cin>>n>>k>>s;
	if(s=="0"&&!k){
		cout<<"Impossible\n";
		return;
	}
	if(c>=4&&c<=6){
		memset(f,0x3f,sizeof(f));
		if((n-1)*(n+2)/2>k){
			cout<<"Impossible\n";
			return;
		}
		for(int i=n;;i++){
			int num=(n-1)*(i+i-n+2)/2;
			if(num>k) break;
			ls[num]=f[num]=i;
		}
		for(int i=1;i<=k;i++)
			for(int j=1,num;j<=k;j++){
				if(j<n) num=j*(j+1)/2;
				else num=(n-1)*(j+j-n+2)/2;
				if(num>i) break;
				if(f[i-num]+j+1<f[i])
					f[i]=f[i-num]+j+1,ls[i]=j;
			}
		if(f[k]<1e9) dfsans(k),cout<<"\n";
		else cout<<"Impossible\n";
		return;
	}
	ans=1e9,dfs(1);
	if(ans==1e9) cout<<"Impossible\n";
	else{
		for(int i=1;i<=ans;i++) cout<<b[i];
		cout<<"\n";
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
