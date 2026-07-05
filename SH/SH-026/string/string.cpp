#include<bits/stdc++.h>
#define int long long
#define N 3005
using namespace std;
int c,n,k,f[N],g[N];
string s,t;
int calc(int n,int i){
	if(i<n)return i*(i+1)/2;
	return (i-n+1)*(n-1)+(n-1)*n/2;
}
void solve(){
	cin>>n>>k>>s;
	if(c<=3){
		for(int v=2;v<(1<<16);v++){
			t.clear();
			int len=0,x=v;
			while(x>1){
				t.push_back((x&1)+'0');
				x/=2;
				++len;
			}
			reverse(t.begin(),t.end());
			if(len<n)continue;
			int flg=0,cnt=0;
			for(int l=0;l<len;l++)
				for(int r=l;r<len;r++){
					if(t.substr(l,r-l+1)<s)++cnt;
					else if(r-l+1==n&&t.substr(l,r-l+1)==s)flg=1;
				}
			if(flg&&cnt==k){
				cout<<t<<'\n';
				return;
			}
		}
		cout<<"Impossible\n";
		return;
	}
	if(4<=c&&c<=6){
		if(k<n*(n+1)/2-1){
			cout<<"Impossible\n";return;}
		if(k==n*(n+1)/2-1){
			cout<<s<<'\n';return;}
		if(n==1){
			cout<<"Impossible\n";return;}
		int flg=0;
		f[0]=-1;
		for(int v=1;v<=k;v++){
			f[v]=2*k+5;
			for(int i=1,j;(j=calc(n,i))<=v;i++){
				if(f[v-j]+1+i<=f[v]){
					f[v]=f[v-j]+1+i;
					g[v]=i;
				}
			}
		}
		if(f[k]>2*k+4){
			cout<<"Impossible\n";return;}
		while(k){
			int i=g[k];
			k-=calc(n,i);
			if(flg)cout<<'1';else flg=1;
			while(i--)cout<<'0';
		}
		cout<<'\n';
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T=1;
	cin>>c>>T;
	while(T--){
		solve();
	}
	return 0;
}