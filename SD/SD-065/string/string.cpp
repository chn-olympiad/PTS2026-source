#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,cnt,a[2005];
void opop(){
	string ans;
	string s;
	ans="";
	cin>>n>>k>>s;
	int cnt=0;
	if(s=="0"){
		cout<<"Impossible\n";
		return ;
	}
	for(int i=1;i<=15;i++){
		ans+='1';
	}
	for(int q=1;q<=15-n;q++){
		for(int i=0;i<pow(2,q);i++){
			string c="";
			for(int j=0;j<q;j++){
				c+=(((i>>j)&1)+'0');
			}
		//	cout<<c<<'\n';
			c="";
			for(int j=0;j<=q;j++){
				c="";
				for(int p=0;p<j;p++){
					c+=(((i>>p)&1)+'0');
				}
				for(int p=j;p<j+n;p++){
					c+=s[p-j];
				}
				for(int p=j+n;p<q+n;p++){
					c+=(((i>>(p-n))&1)+'0');
				}
		//		cout<<c<<'\n';
				cnt=0;
				for(int l=1;l<=q+n;l++){
					//cout<<l/*<<' '<<r<<' '<<c.substr(l-1,r-l+1)<<' '<<s<<' '<<cnt*/<<'\n';
					for(int r=l;r<=q+n;r++){
						if(c.substr(l-1,r-l+1)<s){
							cnt++;
						}
						
						if(cnt>k){
							break;
						}
					}
				}
				if(cnt==k){
					cout<<c<<'\n';
					return ;
				}
			}
		}
	}
	cout<<"Impossible\n";
}
void solve(){
	string ans;
	while(t--){
		opop();	
	}
}
void check(){
	while(t--){
		string ans,q1;
		string s;
		cin>>n>>k>>s;
		if(s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		int len=s.size();
		int op=len*(len+1)/2;
		if(op>k){
			cout<<"Impossible\n";
			continue;
		}
		for(int i=1;i<n;i++){
			op=i*(i+1)/2;
			a[i]=op;
		//	cout<<i<<' '<<a[i]<<'\n';
		}
		a[1]=1;
		for(int i=n;i<=2000;i++){
			/*op=i*(i+1)/2;
			op-=(i-n+2)*(i-n+1)/2;*/
			a[i]=(a[i-1]+(n-1));
			op=a[i];
			if(op>k){
				op=a[i-1];
				int l=0;
				for(int j=1;j<i;j++){
					ans+='0';
				}
				while(op<k){
					ans+='1';
					l=1;
					for(l=1;l<=2000;l++){
						if(op+a[l]>k){
							op+=a[l-1];
				//			cout<<l<<' '<<a[l-1]<<' '<<op<<'\n';
							for(int w=1;w<l;w++){
								ans+='0';
							}
							break;
						}
					}
				//	cout<<op<<'\n';
				}
				cout<<ans<<'\n';
				for(int opp=i-2;opp>max(0,i-6);opp--){
					q1="";
					op=a[opp];
					int l=0;
					for(int j=1;j<i;j++){
						q1+='0';
					}
					while(op<k){
						q1+='1';
						l=1;
						for(l=1;l<=2000;l++){
							cout<<l<<' '<<' '<<a[l]<<' '<<a[l-1]<<' '<<op<<'\n';
							if(op+a[l]>k){
								op+=a[l-1];
								if(op==k){
									break;
								}
								cout<<l<<' '<<a[l-1]<<' '<<op<<'\n';
								for(int w=1;w<l;w++){
									q1+='0';
								}
								break;
							}
							if(op+a[l]==k){
								op+=a[l];
								if(op==k){
									break;
								}
								cout<<l<<' '<<a[l-1]<<' '<<op<<'\n';
								for(int w=1;w<=l;w++){
									q1+='0';
								}
								break;
							}
						}
					//	cout<<"aaaaaaa\n"<<q1<<"\n\n";
					//	cout<<op<<'\n';
					}
					cout<<q1<<"\n\n\n\n";
					if(ans<q1){
						break;
					}
					
				}
				
				ans=q1;
			}
			if(op==k){
				ans="";
				for(int j=1;j<=i;j++){
					ans+='0';
				}break;
			}
		//	cout<<i<<' '<<op<<'\n'; 
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c<=3){
		solve();
	}
	else if(c<=6){
		check();
	}
	
	return 0;
}
