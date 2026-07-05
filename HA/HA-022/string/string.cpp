#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 1010 
ll c,t,n,k,F,mp[maxn],flag;
string a;
bool C(string a,string b,ll k){
	if(a.find(b)==-1) return 0;
	ll cur=0,lena=a.size(),lenb=b.size();
	a="#"+a,b="#"+b;
	for(int s=1;s<=lena;s++){
		ll flag=0;
		for(int e=s;e<=lena;e++){
			if(flag){
				cur++;
				continue;
			}
			if(e-s+1>lenb) break;
			if(b[e-s+1]==a[e]&&lenb==e-s+1) break;
			if(b[e-s+1]<a[e]) break;
			if(b[e-s+1]>a[e]) flag=1;
			cur++;
		}
	}
	return cur==k? 1:0;
}
void dfs(ll now,ll dep){
	if(flag) return;
	if(now>dep){
		string s="";
		for(int i=1;i<=dep;i++){
			if(!mp[i]) s=s+"0";
			else s=s+"1";
		}
		if(C(s,a,k)){
			cout<<s<<'\n';
			flag=1;
		}
		return;
	}
	for(int i=0;i<=1;i++){
		mp[now]=i;
		dfs(now+1,dep);
		if(flag) return;
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		flag=0;
		cin>>n>>k>>a;
		if(c==1||c==2||c==3){
			for(int dep=n;dep<=15;dep++){
				dfs(1,dep);
				if(flag) break;
			}
			if(!flag) cout<<"Impossible\n";
			continue;
		}
	}
	return 0;
} 
