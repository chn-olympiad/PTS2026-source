#include<bits/stdc++.h>
using namespace std;
string s,ans;
const int N=1e5+10;
int n,k,fla=0,c,dp[N];
pair<int,int>fr[N];
int check(string a){
	int ret=0;
	for(int i=0;i<a.size();i++){
		string tmp="";
		for(int j=i;j<a.size();j++){
			tmp.push_back(a[j]);
			if(tmp<s)ret++;
		}
	}	
	return ret;
}
void find(int x){
	if(x==0)return ;
	if(fr[x].second==0){
		ans.push_back('0');
		find(fr[x].first);
	}
	else {
		ans.push_back('1');
		for(int i=1;i<=fr[x].second;i++)ans.push_back('0');
		find(fr[x].first); 
	}
}
void sol(){
	fla=0;
	cin>>n>>k;
	int f0=0,f1=0;
	cin>>s;
	for(int i=0;i<s.size();i++){
		if(s[i]=='0')f0=1;
		else f1=1;
	}
	if(c<=3){
		for(int pre=0;pre<=15;pre++){
			for(int bac=0;bac<=15;bac++){
				if(s.size()+pre+bac>15)continue;
				for(int pb=0;pb<(1<<pre);pb++){
					for(int bb=0;bb<(1<<bac);bb++){
						string fir="",sec="";
						for(int i=0;i<pre;i++){
							if((1<<i)&pb)fir.push_back('1');
							else fir.push_back('0');
						}	
						for(int i=0;i<bac;i++){
							if((1<<i)&&bb)sec.push_back('1');
							else sec.push_back('0');
						}
						string tmp=fir+s+sec;
						if(check(tmp)==k&&(fla==0||ans.size()>tmp.size()))ans=tmp,fla=1;
					}
				}
			}
		}
		if(fla==0)cout<<"Impossible\n";
		else cout<<ans<<"\n";
		return ;
	}
	else if(4<=c&&c<=6){
		int sz=s.size();
		ans=s;
		k-=(sz*(sz+1))/2-1;
		if(k<0)cout<<"Impossible\n";
		else{
			dp[0]=0;
			fr[0]={0,0};
			for(int i=1;i<=k;i++){
				dp[i]=1e9;
				if(i>=sz-1)dp[i]=min(dp[i-(sz-1)]+1,dp[i]),fr[i]={i-(sz-1),0}; 
				for(int j=1;j<sz;j++){
					if(i>=(j*(j+1))/2){
						if(dp[i-(j*(j+1))/2]+1+j<dp[i]){
							dp[i]=dp[i-(j*(j+1))/2]+1+j;
							fr[i]={i-(j*(j+1))/2,j};
						}
					}
				}
			}
			find(k);
			cout<<ans<<"\n";
		}
	} 
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int _;
	cin>>c>>_;
	while(_--){
		sol();
	}
	return 0;
}
