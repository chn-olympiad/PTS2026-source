#include<bits/stdc++.h>
using namespace std;
long long c,T,n,k,f1,f2,f;string s,ans;
void A(int x,string ss){
	if(x==0){
		long long sum=0;
		if((int)ss.find(s)==-1) return ;
		for(int i=1;i<=(int)ss.size();i++)
			for(int j=0;j<(int)ss.size()-i+1;j++){
				string t=ss.substr(j,i);
				if(t<s) sum++;
			}
		if(sum==k) ans=ss,f=1;
		return ;
	}
	A(x-1,ss+"0"),A(x-1,ss+"1");
}
string B(int t){
	long long x=(n-1)*(n-2)/2;string ymy="";
	for(int i=n-2;i>0;i--){
		if(x>t){x-=i;continue;}
		t-=x,x-=i,ymy+="1";
		for(int j=1;j<=i;j++) ymy+="0";
	}
	while(t!=0) t--,ymy+="10";
	return ymy;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s,f1=f2=0;
		if(n<=15&&k<=200){
			for(int i=n;i<=15;i++){
				f=0,A(i,"");
				if(f==1){cout<<ans<<endl;break;}
			}
			if(f==0) cout<<"Impossible"<<endl;
			continue;
		}
		for(int i=0;i<(int)s.size();i++)
			if(s[i]=='1') f1=1;
			else if(s[i]=='0') f2=1;
		if(f1==0){//全0
			if(k<=n*(n+1)/2) cout<<"Impossible"<<endl;
			else{
				long long t=(n-1)*(n-2)/2+k,cnt=t/(n-1),a=t-cnt*(n-1);
				string x=B(a),y=B(a+n-1);
				if(y.size()<x.size()+1) cnt--,swap(y,x);
				for(int i=0;i<cnt;i++) cout<<'0';
				cout<<x<<endl;
			}
		}
	}
	return 0;
}
