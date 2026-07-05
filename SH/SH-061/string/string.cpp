#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,k,q;
string s,sc;
bool flag=false;
void dfs(ll id,ll tar){
	if(id<tar){
		string sk=sc;
		sc=sk+"0";
		dfs(id+1,tar);
		if(flag) return ;
		sc=sk+"1";
		dfs(id+1,tar);
		if(flag) return ;
		sc=sk;
		return ;
	}else{
		ll cnt=0;
		for(ll l=0;l<sc.size();l++)
			for(ll r=l;r<sc.size();r++){
				string sck=sc.substr(l,r-l+1);
				if(sck<s) cnt++;
			}
		if(cnt!=k) return ;
		for(ll l=0;l<=sc.size()-s.size();l++){
			string sck=sc.substr(l,s.size());
			if(sck==s) flag=true;
		}
	}
}
void solveBF(){
	for(q=1;q<=t;q++){
		flag=false;
		cin>>n>>k;
		cin>>s;
		for(ll i=s.size();i<=15;i++){
			sc="";
			dfs(0,i);
			if(flag){cout<<sc<<endl; break;}
		}
		if(flag==false) cout<<"Impossible"<<endl;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	solveBF();
	return 0;
}
