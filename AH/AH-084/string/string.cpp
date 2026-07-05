#include<bits/stdc++.h>
using namespace std;
int c,n,k,mn=1e6,add[1001];
string strans,s1;
int f(string s){
	int cnt=0,flag=0,l=s.size();
	for(int i=0;i<l;i++){
		string p="";
		for(int j=i;j<l;j++){
			p+=s[j];
			if(p<s1) cnt++;
			if(p==s1) flag=1;
		}
	}
	return cnt==k && flag;
}
void dfs(int step,string str){
	if(step>=mn) return ;
	if(c>=0 && c<=3 && step>15) return ;
	if(step>=n && step){
		if(f(str)){
			mn=step;
			strans=str;
		}
	}
	dfs(step+1,str+"0");
	dfs(step+1,str+"1");
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>c>>t;
	while(t--){
		mn=1e6;
		cin>>n>>k>>s1;
		if(c>=0 && c<=3){
			dfs(1,"");
			if(mn!=1e6) cout<<strans<<"\n";
			else cout<<"Impossible\n";
		}else if(c>=4 && c<=6){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible\n";
				continue;
			}
			int flag=0;
			add[1]=1;
			int i;
			for(i=2;;i++){
				if(i<n) add[i]=add[i-1]+i;
				else add[i]=add[i-1]+n-1;
				if(add[i]>k) break;
			}
			for(;i>=1;i--){
				while(k>=add[i] && k>0){
					if(flag) cout<<1;
					for(int j=1;j<=i;j++) cout<<0;
					k-=add[i];
					flag=1;
				}
			}
			cout<<"\n";
		}
	}
	return 0;
}
