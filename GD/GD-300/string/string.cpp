#include<bits/stdc++.h>
using namespace std;
int n,k,f[20000],w[20000];
string s,ans;
bool ok(string df){
	if(df.size()<s.size()){
		return false;
	}int ret=0,cnt=0;
	bool h=false;
	for(int i=0;i<df.size();i++){
		string x="";
		for(int j=i;j<df.size();j++){
			cnt++;
			x+=df[j];
			ret+=(x<s);
			h=max(h,x==s);
		}
	}
	return (ret==k)&&h;
}
bool dfs(string df){
	if(df.size()>ans.size())return false;
	if(ok(df)){ 
		if(df.size()<ans.size()){
			ans=df;
		}
		return true;		
	}bool ret=0;
	for(char i='0';i<='1';i++){
		ret=max(dfs(df+i),ret);
	}return ret;
}
signed main(){ 
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	string s1,s2;
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(c<=3){
			ans="509127659012374";
			if(!dfs("")){
				cout<<"Impossible"<<"\n";
			}else{
				cout<<ans<<"\n";
			}
		}else if(c>=4&&c<=6){
			for(int i=1;i<=n;i++){
				k-=i;	
			}k++;
			if(k<0){
				cout<<"Impossible"<<"\n";
				continue;
			}
			int x=0;
			for(int i=1;i<=k+k;i++){
				f[i]=412423424;
			}
			for(int i=1;x<=k;i++){
				x+=min(i,n-1);
				for(int j=x;j<=k;j++){
					if(f[j]>f[j-x]+i+1){
						f[j]=f[j-x]+i+1;
						w[j]=j-x;
					}
				}
			}int ans=1524514524,cou=0;
			for(int i=0;k>=i*(n-1);i++){
				if(ans>(f[k-i*(n-1)]+i)){
					ans=(f[k-i*(n-1)]+i);
					cou=i; 
				}
			}for(int i=1;i<=n+cou;i++){
				cout<<0;
			}
			k-=cou*(n-1);
			while(k!=0){
				cout<<1;
				for(int i=1;i<=f[k]-f[w[k]]-1;i++){
					cout<<'0';
				}
				k=w[k];
			}cout<<"\n";
		}
	}return 0;
} 
