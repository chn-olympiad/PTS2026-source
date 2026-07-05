#include<bits/stdc++.h>
#define ll long long
#define N 201
using namespace std;
ll c,t,n,k;
string s,ans="Impossible";
bool check(string ss){
	ll sum=0;
	bool f=false;
	for(int l=0;l<ss.size();l++)
	for(int r=l;r<ss.size();r++){
		if(ss.substr(l,r-l+1)==s) f=true;
		else if(ss.substr(l,r-l+1)<s) sum++;
	}
	if(f&&sum==k) return true;
	return false;
}
void bfs(){
	queue<string> q;
	q.push("");
	while(!q.empty()){
		string st=q.front();
		q.pop();
		if(st.size()>15) return ;
		if(check(st)){
			ans=st;
			return ;
		}
		q.push(st+'0');
		q.push(st+'1');
	}
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c==1||c==2||c==3){
			bfs();
			cout<<ans<<endl;
			ans="Impossible";
		}else if(c==4||c==5||c==6){
			ll sum=0;
			for(int len=1;len<n;len++) sum+=n-len+1;
			if(k<sum) cout<<"Impossible"<<endl;
			else{
				while(sum<k){
					sum+=s.size()-1;
					s+='0';
				}
				if(sum==k) cout<<s<<endl;
				else cout<<"Impossible"<<endl;
			}
		}else if(c==7||c==8||c==9){
			ll sum=0;
			string ls1="",ls2="";
			for(int i=0;i<11;i++){
				for(int j=0;j<11;j++){
					if(check(ls1+s+ls2)){
						ans=ls1+s+ls2;
						break;
					}
					ls2+='0';
				}
				ls1+='0';
				if(ans!="Impossible") break;
			}
			cout<<ans<<endl;
			ans="Impossible";
		}else{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}

