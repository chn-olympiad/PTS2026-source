#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=55,INF=1e9;
int ans,len;string s,cr,now;
int n,k,a[N],f[N];
void dfs(int u){
	if(u>=len){
		bool inc=0;
		for(int i=0;i<len;i++){
			bool fnd=1;
			for(int j=0;j<n;j++){
				if(s[j]!=now[i+j]){
					fnd=0;
					break;
				}
			}
			if(fnd){inc=1;break;}
		}
		if(!inc)return ;
		int cnt=0;
		for(int i=0;i<len;i++){
			string p="";
			for(int j=1;i+j-1<len;j++){
				p+=now[i+j-1];
				cnt+=(p<s);
			}
		}
		if(cnt==k){ans=len;cr=now;}
		return ;
	}
	dfs(u+1);now[u]='1';
	if(ans!=INF)return ;
	dfs(u+1);now[u]='0';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int Cn,Tn;cin>>Cn>>Tn;
	while(Tn--){
		ans=INF;cr="";
		cin>>n>>k;cin>>s;
		if(Cn<=3){
			for(len=n;len<=15;len++){
				now="";for(int i=1;i<=len;i++)now+='0';
				dfs(0);if(ans!=INF)break;
			}
			if(ans==INF)cout<<"Impossible\n";
			else cout<<cr<<'\n';
		}
		else if(Cn<=6){
			int cnt=0,con=0;
			for(cnt=1;;cnt++){
				if(cnt<n){
					con=cnt*(cnt+1)/2;
					if(con>k){cnt--;break;}
					a[cnt]=con;
				}
				else if(cnt==n){
					con=n*(n+1)/2-1;
					if(con>k){cnt--;break;}
					a[cnt]=con;
				}
				else {
					con+=n-1;
					if(con>k){cnt--;break;}
					a[cnt]=con;
				}
			}
			cout<<"Impossible\n";
		}
		else cout<<"Impossible\n";
	}
	return 0;
}

