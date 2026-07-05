#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
pair<int,int> check(string x){
	int cnt=0,fl=0;
	for(int i=0;i<x.size();i++){
		string tp="";
		for(int j=i;j<x.size();j++){
			tp+=x[j];
			if(tp<s)cnt++;
			if(tp==s)fl=1;
		}
	} 
	return {cnt,fl};
}
int minn=1e9;
string minp="";
void dfs(string s){
	if(s.size()>=minn)return;
	if(s.size()>=n){
		pair<int,int> tp=check(s);
		if(tp.first==k&&tp.second==1){
			minn=s.size();
			minp=s;
			return;
		}
		if(tp.first>k)return;
	}
	dfs(s+"0");
	dfs(s+"1");
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c>=1&&c<=3){
			minn=15,minp="";
			dfs("");
			//cout<<check("001100")<<"\n";
			if(minp!="")cout<<minp<<"\n";
			else cout<<"Impossible\n";
		}
		else if(c>=4&&c<=6){
			int tp=(1+n-1)*(n-1)/2+(n-1);
			if(tp>k){
				cout<<"Impossible\n";
				continue;
			}
			k-=tp;
			tp=k/(n-1);
			k=k%(n-1);
			cout<<s;
			for(int i=1;i<=tp;i++)cout<<"0";
			if(k){
				int i=1;
				cout<<"1";
				while(k){
					if(k>=i){
						cout<<"0";
						k-=i,i++;
						if(k==0)break;
					}
					else{
						cout<<"1";
						i=1;
					}
				}
			}
			cout<<"\n";
		}
		else if(c>=7&&c<=9||c==0){
			int tp=n-1;
			if(k<tp){
				cout<<"Impossible\n";
				continue;
			}
		}
	}
	return 0;
}
/*
0 1
1 1
1
*/
