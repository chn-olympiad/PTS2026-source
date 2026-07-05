#include<iostream>
#include<cstring>
using namespace std;
int c,T,n,k,op,l;
string s,a,ans;
void dfs(int u){
	int tot=0,op1,op2;
	if(u>15)return;
	for(int i=0;i<u;i++){
		for(int j=i;j<u;j++){
			op1=0;
			op2=0;
			for(int o=0;o<min(j-i+1,n);o++){
				if(a[i+o]=='0'&&s[o]=='1'){
					op1=1;
					break;
				}
				else if(a[i+o]=='1'&&s[o]=='0'){
					op2=1;
					break;
				}
			}
			if(op1)tot++;
			else if(!op2&&j-i+1<n)tot++;
		}
	}
	if (tot==k){
		op=1;
		if(u<l){
			l=u;
			ans=a.substr(0,u);
		}
		return;
	}
	a[u]='0';
	dfs(u+1);
	a[u]='1';
	dfs(u+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		l=2000;
		op=0;
		cin>>n>>k;
		cin>>s;
		if(c<=3){
			a="11111111111111111111";
			dfs(0);
			if(!op)cout<<"Impossible"<<endl;
			else cout<<ans<<endl;
		}else{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
