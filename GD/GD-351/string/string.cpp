#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int C,T;
int n,k;
int const maxn=200;
string s;
vector<string>vt;
string ans;
string ss;
int bfs(){
	queue<pair<int,string>>qu;
	qu.push({-k,ss});
	int tot=300000;
	while(!qu.empty()&&tot){
		tot--;
		string c1=qu.front().second;
		string c2=c1;
		string c3=c1;
		string c4=c1;
		int sp=-qu.front().first;
		int sp1=sp;
		int sp2=sp;
		int sp3=sp;
		int sp4=sp;
		qu.pop();
		c1='0'+c1;
		c2='1'+c2;
		c3+='0';
		c4+='1';
		string cc1;
		for(int i=0;i<c1.size();i++){
			cc1+=c1[i];
			if(cc1<ss){
				sp1--;
			}
		}
		if(sp1==0){
			ans=c1;
			return 1;
		}
		if(sp1>0&&sp1<sp){
			qu.push({-sp1,c1});
		}
		string cc3;
		for(int i=c3.size()-1;i>=0;i--){
			cc3=c3[i]+cc3;
			if(cc3<ss){
				sp3--;
			}
		}
		if(sp3==0){
			ans=c3;
			return 1;
		}
		if(sp3>0&&sp3<sp){
			qu.push({-sp3,c3});
		}
		string cc2;
		for(int i=0;i<c2.size();i++){
			cc2+=c2[i];
			if(cc2<ss){
				sp2--;
			}
		}
		if(sp2==0){
			ans=c2;
			return 1;
		}
		if(sp2>0&&sp2<sp){
			qu.push({-sp2,c2});
		}
		string cc4;
		for(int i=c4.size()-1;i>=0;i--){
			cc4=c4[i]+cc4;
			if(cc4<ss){
				sp4--;
			}
		}
		if(sp4==0){
			ans=c4;
			return 1;
		}
		if(sp4>0&&sp4<sp){
			qu.push({-sp4,c4});
		}
	}
	return 0;
}
void sol(){
	cin>>n>>k;
	cin>>s;
	ss=s;
	for(int l=0;l<n;l++){
		string c;
		for(int r=l;r<n;r++){
			c+=s[r];
			if(c<s){
				k--;
			}
		}
	}
	if(k<0){
		cout<<"Impossible\n";
		return;
	}
	if(k==0){
		cout<<s<<"\n";
		return;
	}
	if(bfs()){
		cout<<ans<<"\n";
		return;
	}
	cout<<"Impossible\n";
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>C>>T;
	while(T--){
		sol();
	}
	
	return 0;
}
