#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const ll N=210;
ll c,_,n,k;
string s;
namespace Device{
	char t[N];
	bool flag;
	bool check(ll l){
		string tmp;
		ll num=0;
		for (int i=1;i+n-1<=l;i++){
			tmp="";
			for (int j=0;j<n;j++) tmp+=t[i+j];
			if(tmp==s) goto end;
		}
		return false;
		end:;
		for (int i=1;i<=l;i++){
			tmp="";
			for (int j=i;j<=l;j++){
				tmp+=t[j];
				if(tmp<s) num++;
			}
		}
		if(num==k) return true;
		return false;
	}
	void dfs(ll nw){
		if(flag) return ;
		if(nw==16) return ;
		if(nw>=n&&check(nw)){
			flag=true;
			for (int i=1;i<=nw;i++) cout<<t[i];
			puts("");
			return ;
		}
		nw++;
		t[nw]='0';
		dfs(nw);
		t[nw]='1';
		dfs(nw);
	}
	void solve(){
		flag=false;
		dfs(0);
		if(!flag) puts("Impossible");
	}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();
	_=read();
	while(_--){
		n=read();
		k=read();
		cin>>s;
		if(c>=1&&c<=3) Device::solve();
	}
}
