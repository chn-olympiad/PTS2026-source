#include<iostream>
using namespace std;
const int N=3005;
int c,T,n,k;
pair<int,int> f[N];
pair<int,string> ans;
string s,t;
int calc(int n){
	int sum=0;
	for(int l=0;l<n;l++)
		for(int r=l;r<n;r++)sum+=(t.substr(l,r-l+1)<s);
	return sum;
}
void dfs(int l){
	int S=calc(l);
	if(S>k||l>15)return ;
	if(S==k&&t.find(s)!=t.npos){
		ans=min(ans,make_pair((int)t.size(),t));
		return ;
	}
	t+="0";
	dfs(l+1);
	t.pop_back();
	t+="1";
	dfs(l+1);
	t.pop_back();
}
void pb(int x){
	int z=f[x].second;
	if(z==0)return ;
	s+="1";
	for(int i=1;i<=z;i++)s+="0";
	pb(x-(z+1)*z/2);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		ans.first=1e9;
		if(c<=3){
			dfs(0);
			if(ans.first==1e9)cout<<"Impossible\n";
			else cout<<ans.second<<"\n";
		}else{
			k-=(n+1)*n/2-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			while(k>=n-1){
				k-=n-1;
				s+="0";
				string S=s;
				for(int i=1;i<=k;i++)f[i]=make_pair(1e9,0);
				f[0]=make_pair(0,0);
				for(int i=1;i<=k;i++)
					for(int j=1;j<=n-1;j++){
						if(i>=(j+1)*j/2){
							int lst=i-(j+1)*j/2;
							f[i]=min(f[i],make_pair(f[lst].first+1,j));
						}else break;
					}
				if(f[k].first!=1e9){
					pb(k);
					ans=min(ans,make_pair((int)s.size(),s));
				}
				s=S;
			}
			if(ans.first==1e9)cout<<"Impossible\n";
			else cout<<ans.second<<"\n";
		}
	}
	return 0;
}

