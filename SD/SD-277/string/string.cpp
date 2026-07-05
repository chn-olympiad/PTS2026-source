#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,p[1010],ss[1010];
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		int f2=1;
		for(int i=0;i<n;i++){
			ss[i]=s[i]-'0';
			if(ss[i]==1) f2=0;
		}
		if(f2&&n>15){
			if((k-n)%(n-1)==0){
				for(int i=1;i<=(k-n)/(n-1);i++){
					cout<<0;
				}
				for(int i=1;i<=n;i++) cout<<0;
				cout<<"\n";
			}else{
				cout<<"Impossible\n";
			}
			continue;
		}
		string s1="1111111111111111";
		int f1=0;
		for(int i=0;i<(1<<15);i++){
			int cnt=0,f=0,id=0;
			for(int j=0;j<15;j++){
				if(i&(1<<j)) p[j]=1;
				else p[j]=0;
			}
			for(int j=0;j<15;j++){
				f=1;
				for(int l=j,kk=0;l<j+n;kk++,l++){
					if(p[l]!=ss[kk]) f=0;
				}
				if(f) id=j+n;
			} 
			if(!id) continue;
			int ans=0;
			for(int j=id;j<=15;j++){
				ans=0;
				for(int l=0;l<j;l++){
					string x="";
					for(int ll=l;ll<j;ll++){
						x+=char(p[ll]+'0');
//						if(l==0&&t==1) cout<<x<<"\n";
						if(x<s) ans++;
					}
				}
				if(ans==k){
					string x="";
					for(int l=0;l<j;l++){
						x+=char(p[l]+'0');
					}
					
					if(s1>x){
						s1=x;

					}
					f1=1;
					break;
				}
			}
			
		}
		if(f1) cout<<s1<<"\n";
		else cout<<"Impossible\n";
	}
	return 0;
}

