#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
int k;
int n;
string H;
bool cal(string h){
	int sum=0;
	bool fl=0;
	for(int i=0;i<h.size();i++){
		string K;
		for(int j=i;j<h.size();j++){
			K+=h[j];
			if(K<H)sum++;
			if(K==H)fl=1; 
		}
	}	
	if(sum==k&&fl){
		cout<<h<<"\n";
		return 1;
	}
	return 0;
}
int L=0;
bool dfs(int u,string t){
	if(u==L+1){
		return cal(t);	
	}
	if(dfs(u+1,t+"0"))return 1;
	if(dfs(u+1,t+"1"))return 1;
	return 0;
}
void solve(){
	cin>>n>>k;
	cin>>H;
	for(int i=1;i<=16;i++){
		L=i;
		if(dfs(1,"")){
			return;
		}
	}
	cout<<"Impossible\n";
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)solve();
	return 0;
}

