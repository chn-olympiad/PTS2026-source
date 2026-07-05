#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3){
			string t;
			bool pd=0;
			for(int m=n;m<=15;m++){
				if(m*(m+1)/2<=k) continue;
				for(int x=0;x<(1<<m);x++){
					t=" ";
					for(int i=1;i<=m;i++)
						t+=(((x>>i-1)&1)+'0');
					//if(t.size()<=5)cerr<<x<<' '<<t<<'\n';
					vector<string> a;
					for(int i=1;i<=m;i++)
						for(int j=1;i+j-1<=m;j++)
							a.push_back(t.substr(i,j));
					sort(a.begin(),a.end());
					/*if(t.size()<=3){
						for(string v:a)  cerr<<v<<' ';
						cerr<<"\n";
					}*/
					if(a[k]==s&&a[k-1]!=s){pd=1;break;}
				}
				if(pd) break;
			}
			if(pd) cout<<t.substr(1,1e9)<<'\n';
			else cout<<"Impossible\n";
		}else if(C<=6){
			if(k<n*(n+1)/2-1){cout<<"Impossible\n";continue;}
			k-=n*(n+1)/2-1;
			cout<<s;
			int y=n-1;
			while(k){
				if(k>=y) cout<<'0',k-=y;
				else cout<<'1',y=0;
				if(y<n-1) y++;
				cerr<<y<<'\n'; 
			}
			cout<<'\n';
		}
	}
	return 0;
}
