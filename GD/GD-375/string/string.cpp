#include<bits/stdc++.h>

using namespace std;

int T,n,k,rht;
string s,t;
int sum=0;

int check(int len,string x){
	int res=0;
	for(int l=0;l<len;l++){
		for(int i=0;i+l<len;i++){
			string p;
			for(int j=i;j<=i+l;j++){
				p=p+x[j];
			}
			if(p<s){
				res++;
			}
		}
	}
	return res;
}

void dfs(int len,string x,int lst){
	int m=check(len,x);
	if(len>=sum||lst==m) return ;
	if(m==k){
		t=x;
		sum=len;
		return ;
	}
	if(m>k) return ;
	lst=m;
	dfs(len+1,"0"+x,lst);
	dfs(len+1,"1"+x,lst);
	dfs(len+1,x+"0",lst);
	dfs(len+1,x+"1",lst);
	return ;
}

int main( ){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>rht>>T;
	while(T--){
		cin>>n>>k>>s;
		sum=3000;
		dfs(n,s,-1);
		if(sum==3000){
			cout<<"Impossible"<<endl;
			continue;
		}
		cout<<t<<endl;
		
	}
	return 0;
}
