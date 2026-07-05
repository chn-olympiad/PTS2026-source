#include<bits/stdc++.h>
using namespace std;
int f[3010],g[3010],p[3010];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int _,t;
	cin>>_>>t;
	while(t--){
		int n,k;
		string s;
		cin>>n>>k>>s;
		bool flg=0;
		for(int i=0;i<s.size();i++){
			if(s[i]!='0')flg=1;
		}
		if(_==4||_==5||_==6){
			int sm=0;
			for(int i=n;i>=2;i--)sm+=i;
			if(sm>k||n==1){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<=k;i++)f[i]=2e9;
			f[sm]=n;
			for(int i=0;i<=k;i+=(n-1))f[sm+i]=n+i/(n-1),p[sm+i]=1;
			for(int i=sm+1;i<=k;i++){
				for(int j=1;j<=k;j++){
					int t=0;
					if(j<n)t=j*(j+1)/2;
					else if(j==n)t=sm;
					else t=sm+(j-n)*(n-1);
					if(i>=t){
						if(f[i-t]+j+1<f[i])f[i]=f[i-t]+j+1,g[i]=j,p[i]=2;
					}
				}
			}
			int x=k;
			string ans="";
			while(1){
				if(p[x]==1){
					for(int i=1;i<=n+(x-sm)/(n-1);i++)ans='0'+ans;
					break;
				}
				int j=g[x];
				for(int i=1;i<=j;i++)ans='0'+ans;
				ans='1'+ans;
				int t=0;
				if(j<n)t=j*(j+1)/2;
				else if(j==n)t=sm;
				else t=sm+(j-n)*(n-1);
				x-=t;
			}
			cout<<ans<<"\n";
			continue;
		}
//		s='%'+s;
		bool fl=0;
		for(int m=1;m<=15;m++){
			for(int t=0;t<(1<<m);t++){
				string a="";
				for(int i=0;i<m;i++){
					a+=((bool)(t&(1<<i))+'0');
				}
				if(a.find(s)==-1)continue;
				int ct=0;
				for(int l=0;l<m;l++){
					string g="";
					for(int r=l;r<m;r++){
						g+=a[r];
						if(g<s)ct++;
					}
				}
				if(ct==k){
					fl=1;
					cout<<a<<"\n";
					break;
				}
			}
			if(fl)break;
		}
		if(!fl)cout<<"Impossible\n";
	}
	return 0;
} 
