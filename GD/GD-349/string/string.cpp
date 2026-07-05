#include<bits/stdc++.h>
using namespace std;
const int N=2e2+10,M=50+5,K=2e3+10;
int test_id;
int n,k,su;
bool f[K][K];
char lsk[N],rsk[N]; int lt,rt;
string s,ns,nns,ans;
int sz;
void update_ans(){
	ns="";
	for(int i=1;i<=lt;i++) ns+=lsk[i];
	ns+=s;
	for(int i=1;i<=rt;i++) ns+=rsk[i];	
	int m=ns.size();
	int cnt=0;
	for(int l=1;l<=m;l++){
		nns="";
		bool fl=0;
		for(int r=l;r<=m;r++){
			nns+=ns[r-1];
			if(!fl&&nns[r-l]>s[r-l]) 
				break; 
			else if(nns[r-l]<s[r-l]) fl=1;
			if(s!=nns) ++cnt;
		}
	}
	if(cnt==k){
		if(ans==""||ans.size()>ns.size()) ans=ns;
		return;	
	}
	return;
}
void dfsri(int p){
	update_ans();
	if(sz+p>=15) return;
	rsk[++rt]='0';
	dfsri(p+1);
	rsk[rt]='1';
	dfsri(p+1); 
	--rt; 	
}
void dfsle(int p){
	sz=p+s.size(); dfsri(0);
	if(sz>=15) return;
	lsk[++lt]='0';
	dfsle(p+1);
	lsk[lt]='1';
	dfsle(p+1); 
	--lt; 
}
int S(int x){ return x*(x-1)/2-(x>n?x-n+1:0); }
void solve(){
	cin>>n>>k>>s;
	if(test_id<4){
		lt=rt=0; ans="";
		dfsle(0);
		if(ans=="") cout<<"Impossible\n";
		else cout<<ans<<"\n";
		return;
	}else if(test_id<7){
		memset(f,0,sizeof(f));
		if(S(n)>k) cout<<"Impossible\n";
		else{
			f[0][S(n)]=1;
			int lmt=0; 
			for(int i=0;i<=50;i++){
				for(int add=1;add<=k;add++)
					for(int j=1;j+S(add)<=k;j++) 
						f[i+1+add][j+S(add)]|=f[i][j];
				for(int add=1;i+1+add<=k;add++)if(f[i+1+add][k]==1)	
					lmt=(!lmt?i+1+add:min(lmt,i+1+add));		
			}
		}
	}
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T; cin>>test_id>>T;
	while(T--) solve();
	return 0;
}
