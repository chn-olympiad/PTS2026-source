#include<iostream>
#include<cstdio>
#include<string>
using namespace std;
long long n,m,found=0;
string s;
long long fun(string s,string t){
	for(int i=0;s[i]&&t[i];++i){
		if(s[i]>t[i]){
			return 1;
		}
		if(s[i]<t[i]){
			return -1;
		}
	}
	if(s.size()==t.size()){
		return 0;
	}
	else if(s.size()>t.size()){
		return 1;
	}
	return -1;
}
void chk(string k){
	if(k.find(s)==-1){
		return;
	}
	long long cnt=0;
	for(int i=0;k[i]&&cnt<=m;++i){
		for(int j=i;k[j];++j){
			long long tk=fun(s,k.substr(i,j-i+1));
			if(tk==1){
				++cnt;
			}
			if(tk==-1){
				break;
			}
		}
	}
	if(cnt==m){
		found=1;
		cout<<k<<endl;
	}
}
void dfs(string k){
	if(k.size()>=n){
		chk(k);
		return;
	}
	dfs(k+"0");
	if(found){
		return;
	}
	dfs(k+"1");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	long long t;
	cin>>t>>t;
	while(t--){
		found=0;
		cin>>n>>m>>s;
		for(int i=n;!found&&i<=15;++i){
			n=i;
			dfs("");
		}
		if(!found){
			cout<<"Impossible\n";
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
