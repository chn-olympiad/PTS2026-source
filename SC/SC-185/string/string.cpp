#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=205;
int c,T,n,k;
string s;
bool lss(string a,string b){
	if(a.size()==b.size()){
		return a<b;
	}else if(a.size()<b.size()){
		int len=a.size();
		for(int i=0;i<len;i++){
			if(a[i]<b[i]){
				return true;
			}else if(a[i]>b[i]){
				return false;
			}
		}
		return true;
	}else{
		int len=b.size();
		for(int i=0;i<len;i++){
			if(a[i]<b[i]){
				return true;
			}else if(a[i]>b[i]){
				return false;
			}
		}
		return false;
	}
	return true;
}
int count(string a,string b){
	int len=a.size(),cnt=0;
	for(int i=0;i<len;i++){
		for(int j=i;j<len;j++){
			string now="";
			for(int l=i;l<=j;l++){
				now+=a[l];
			}
			if(lss(now,b)==true){
				cnt++;
			}
		}
	}
	return cnt;
}
int calc(int n,int k1,int k2){
	int tmp=k1*k2;
	tmp+=k1*(k1+n*2+1)/2;
	tmp+=k2*(k2+n*2-1)/2;
	return tmp;
}
queue<string> q;
string bfs(){
	if(s=="0")return "Impossible";
	while(!q.empty())q.pop();
	q.push(s);
//	cout<<"sbwanyi"<<s<<"\n";
	while(!q.empty()){
		string now=q.front();
//		cout<<"<<"<<now<<'\n';
		q.pop();
		if(count(now,s)>k||now.size()>=200)continue;
		else if(count(now,s)==k){
			return now;
		}
		string tmp="";
		tmp="0"+now;
		q.push(tmp);
		tmp=now+"0";
		q.push(tmp);
		tmp=now+"1";
		q.push(tmp);
		tmp="1"+now;
		q.push(tmp);
	}
	return "Impossible";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(n<=15){
			cout<<bfs()<<'\n';
			continue;
		}
		int cnt=0;
		string ans=s;
		s="#"+s;
		for(int i=1;i<=n;i++){
			if(s[i]=='0'){
				cnt++;
			}
		}
		if(cnt==n){
			cout<<"Impossible\n";
			continue;
		}
		if(cnt==0){
			if(k<n){
				cout<<"Impossible\n";
				continue;
			}else{
				int mn=0;
				int tot=-1;
				int ansk1=-1,ansk2=-1;
				for(int i=1;i<=200;i++){
					mn=10000000000000000;
					for(int k1=0;k1<=i;k1++){
						for(int k2=0;k2<=i-k1;k2++){
							int now=calc(n,k1,k2);
							if(now==k){
								tot=i;
								ansk1=k1;
								ansk2=k2;
								break;
							}
							mn=min(mn,calc(n,k1,k2));
						}
						if(tot!=-1)break;
					}
					if(tot!=-1)break;
					if(mn>k)break;
				}
				if(tot!=-1){
					for(int i=1;i<=ansk1;i++){
						ans="0"+ans;
					}
					for(int i=1;i<=ansk2;i++){
						ans=ans+"0";
					}
					cout<<ans<<'\n';
				}else{
					cout<<"Impossible\n";
				}
				continue;
			}			
		}
		int st=0;
		bool flag=true;
		string nnn="";
		for(int i=1;i<=n;i++){
			if(s[i]=='1'){
				st=i;
				break;
			}
		}
		for(int i=st;i<=n;i++){
			if(s[i]=='0'){
				flag=false;
				break;
			}
		}
		if(flag==true){
			int tot=-1;
			int pre=st-1;
			for(int i=1;;i++){
				int now=(i+max(0ll,i-pre))*(i-max(0ll,i-pre)+1)/2;
				if(now*(n-st+1)==k){
					tot=i;
					break;
				}else if(now*(n-st+1)>k){
					break;
				}
			}
			if(tot==-1){
				cout<<"Impossible\n";
			}else{
				for(int i=1;i<=tot;i++){
					ans="0"+ans;
				}
				cout<<ans<<'\n';
			}
			continue;
		}
		cout<<"0000000000000000000"<<s<<"11111111111"<<'\n';
	}
	return 0;
}
