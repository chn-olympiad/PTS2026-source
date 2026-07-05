#include<bits/stdc++.h>
using namespace std;
int c,T,n,k;
const int inf=1e9;
string s;
namespace sub1{
	bool check(int m,int S){
		string t;
		for(int i=0;i<m;i++){
			if((S>>i)&1) t+=(char)('0'+1);
			else t+='0';
		}
		bool flag=false;
		int cnt=0;
		for(register int l=0;l<m;l++){
			for(register int r=l;r<m;r++){
				string tmp;
				for(int k=l;k<=r;k++) tmp+=t[k];
				if(tmp<s) cnt++;
				else if(tmp==s) flag=true;
			}
		}
		return (flag && cnt==k);
	}
	void solve(){
		int ans=-1,tp=0;
		for(register int len=n;len<=15;len++){
			for(register int s=0;s<(1<<len);s++){
				if(check(len,s)){
					ans=s,tp=len;
					break;
				}
			}
			if(ans!=-1) break;
		}
		if(ans==-1) cout<<"Impossible"<<'\n';
		else{
			for(int i=0;i<tp;i++) cout<<((ans>>i)&1);
			cout<<'\n';
		}
	}
}
namespace sub2{
	int f[2005][2],val[2005],pre[2005][2];
	pair<int,int> lst[2005][2];
	int cal(int m){
		int ans=0;
		for(int i=1;i<=m;i++) ans+=min(n-1,m-i+1);
		return ans;
	}
	void solve(){
		memset(f,0x3f,sizeof(f));
		memset(pre,0,sizeof(pre));
		memset(lst,0,sizeof(lst));
		for(int i=1;i<=k;i++) val[i]=cal(i);
		f[0][0]=0,pre[0][0]=0,lst[0][0]={0,0};
		for(int i=val[n];i<=k;i++){
			for(int j=1;val[j]<=i && j<=k;j++){
				for(int a=0;a<=1;a++){
					if(f[i-val[j]][a]+j+1<f[i][a|(j>=n)]){
						f[i][a|(j>=n)]=f[i-val[j]][a]+j+1;
						pre[i][a|(j>=n)]=j,lst[i][a|(j>=n)]=make_pair(i-val[j],a);
					}
				}
			}
		}
		if(f[k][1]>=inf) cout<<"Impossible"<<'\n';
		else{
			string ans;
			pair<int,int> now;
			now=make_pair(k,1);
			while(pre[now.first][now.second]){
				for(int i=1;i<=pre[now.first][now.second];i++) ans+='0';
				now=lst[now.first][now.second];
				if(pre[now.first][now.second]) ans+='1';
			}
			cout<<ans<<'\n';
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c<=3) sub1::solve();
		else if(c<=6) sub2::solve();
	}
} 
