#include<bits/stdc++.h>
using namespace std;
int n,t,x,y,a,b,s,r,p[100005];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>n>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		p[x]++,p[y]++;
	}
	cin>>t;
	for(int i=1;i<=n;i++)if(p[i]==n-1)r=i;
	while(t--){
		cin>>x>>y>>a>>b>>s;
		if(x==y){
			cout<<"1\n";
			continue;
		}
		if(s==1){
			if(a==0)b?cout<<"1\n":cout<<"0\n";
			else if(b==0)a?cout<<"1\n":cout<<"0\n";
			else if(x==r||y==r)cout<<"2\n";
			else cout<<"3\n";
		}
		else if(s==2){
			if(x==r||y==r)cout<<(a+1)*(b+1)<<"\n";
			else if(a&&b)cout<<"7\n";
			else if(a||b)cout<<"2\n";
			else cout<<"0\n";
		}
		else{
			if(x==r||y==r)cout<<(a+1)*(b+1)<<"\n";
			else cout<<(a*2+1)*(b*2+1)<<"\n";
		}
	}
}
