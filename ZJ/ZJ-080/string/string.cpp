#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2000;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return x*f;
}
int c,t,n,k;
bool ooo;
char s[N];
// int val(int x){
// 	if(x>=n)return (x+1)*(n-1)-(n-1)*(n)/2;
// 	return (x+1)*x-(x)*(x+1)/2;
// }
bool check2(string s1){
	int o=s1.size();
	o=min(o,n);
	for(int i=0;i<o;i++){
		if(s1[i]<s[i])return 1;
		if(s1[i]>s[i])return 0;
	}
	if(s1.size()<n)return 1;
	return 0;
}
bool check(string s1){
	int len1=s1.size(),flag=0;
	for(int i=0;i<=len1-n;i++){
		int tot=0;
		flag=0;
		for(int j=i;j<=i+n-1;j++){
			if(s[tot]!=s1[j]){
				flag=1;
				break;
			}
			tot++;
		}
		if(flag==0)break;
	}
	if(flag)return 0;
	int summ=0;
	for(int i=0;i<len1;i++){
		string s2="";
		for(int j=i;j<len1;j++){
			s2+=s1[j];
			if(check2(s2)){
				summ++;
			}
		}
	}
	if(summ==k)return 1;
	return 0;
}
void dfs(int u,string s1,int c){
	if(ooo)return;
	if(u==c+1){
		if(check(s1)){
			cout<<s1<<'\n';
			ooo=1;
		}
		return;
	}
	dfs(u+1,s1+'0',c);
	if(ooo)return;
	dfs(u+1,s1+'1',c);
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(s[0]=='0'&&n==1&&k!=0){
			cout<<"Impossible"<<'\n';
			continue;
		}
		for(int i=n;i<=15;i++){
			dfs(1,"",i);
			if(ooo)break;
		}
		if(ooo){
			ooo=0;
			continue;
		}
		else{
			cout<<"Impossible"<<'\n';
			ooo=0;
			continue;
		}
		// string ret=s;
		// int len0=n;
		// while(k){
		// 	if(val(len0+1)<k){
		// 		len0++;
		// 		ret+='0';
		// 		continue;
		// 	}else if(val(len0+1)>k){
		// 		ret+='1';
		// 		k-=val(len0);
		// 		len0=0;
		// 	}else if(val(len0+1)==k){
		// 		ret+='0';
		// 		break;
		// 	}
		// }
		// cout<<ret<<'\n';
	}
	return 0;
}